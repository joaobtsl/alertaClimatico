#include <Arduino.h>
#include <ArduinoJson.h>
#include <HTTPClient.h>
#include <PubSubClient.h>
#include <WiFi.h>
#include <WiFiClient.h>
#include <WiFiClientSecure.h>

#include "RiskLogic.h"
#include "config.h"

WiFiClient mqttWifiClient;
PubSubClient mqttClient(mqttWifiClient);

bool previousAlertActive = false;
bool latestApiOk = false;
RiskResult latestRisk;
unsigned long lastWeatherCheckMs = 0;
unsigned long lastMqttReconnectAttemptMs = 0;
unsigned long lastBoardBlinkMs = 0;
unsigned long lastButtonChangeMs = 0;
bool boardLedState = false;
bool forceButtonWasPressed = false;
volatile bool activityBlinkEnabled = false;

RiskThresholds thresholds = {
  MODERATE_RAIN_MM,
  HEAVY_RAIN_MM,
  HIGH_PRECIPITATION_PROBABILITY,
  STRONG_WIND_GUST_KMH,
  CRITICAL_WIND_GUST_KMH
};

String weatherUrl() {
  String url = "https://api.open-meteo.com/v1/forecast?latitude=";
  url += String(LATITUDE, 6);
  url += "&longitude=";
  url += String(LONGITUDE, 6);
  url += "&hourly=weather_code,precipitation,precipitation_probability,wind_gusts_10m";
  url += "&forecast_hours=";
  url += String(FORECAST_HOURS);
  url += "&timezone=";
  url += TIMEZONE;
  return url;
}

void activityLedTask(void* parameter) {
  (void)parameter;

  bool activityLedState = false;
  for (;;) {
    if (activityBlinkEnabled) {
      activityLedState = !activityLedState;
      digitalWrite(ACTIVITY_LED_PIN, activityLedState ? HIGH : LOW);
      vTaskDelay(pdMS_TO_TICKS(ACTIVITY_LED_BLINK_INTERVAL_MS));
      continue;
    }

    if (activityLedState) {
      activityLedState = false;
      digitalWrite(ACTIVITY_LED_PIN, LOW);
    }
    vTaskDelay(pdMS_TO_TICKS(50));
  }
}

void startActivityBlink() {
  activityBlinkEnabled = true;
}

void stopActivityBlink() {
  activityBlinkEnabled = false;
  digitalWrite(ACTIVITY_LED_PIN, LOW);
}

void updateBoardLedHeartbeat() {
  if (BOARD_LED_PIN == ACTIVITY_LED_PIN && activityBlinkEnabled) {
    return;
  }

  const unsigned long now = millis();
  if (now - lastBoardBlinkMs >= BOARD_LED_BLINK_INTERVAL_MS) {
    lastBoardBlinkMs = now;
    boardLedState = !boardLedState;
    digitalWrite(BOARD_LED_PIN, boardLedState ? HIGH : LOW);
  }
}

void connectWifi() {
  if (WiFi.status() == WL_CONNECTED) {
    return;
  }

  Serial.print("Conectando ao Wi-Fi ");
  Serial.println(WIFI_SSID);
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.print("Wi-Fi conectado. IP: ");
  Serial.println(WiFi.localIP());
}

bool reconnectMqtt() {
  if (mqttClient.connected()) {
    return true;
  }

  const unsigned long now = millis();
  if (now - lastMqttReconnectAttemptMs < MQTT_RECONNECT_INTERVAL_MS) {
    return false;
  }
  lastMqttReconnectAttemptMs = now;

  Serial.print("Conectando ao MQTT Ubidots...");
  const String clientId = String("esp32-storm-") + String((uint32_t)ESP.getEfuseMac(), HEX);
  const bool connected = mqttClient.connect(clientId.c_str(), UBIDOTS_TOKEN, "");

  if (connected) {
    Serial.println(" conectado.");
  } else {
    Serial.print(" falhou, rc=");
    Serial.println(mqttClient.state());
  }

  return connected;
}

bool fetchForecast(ForecastSample* samples, size_t maxSamples, size_t* sampleCount) {
  *sampleCount = 0;

  WiFiClientSecure secureClient;
  secureClient.setInsecure();

  HTTPClient http;
  const String url = weatherUrl();
  Serial.print("Consultando Open-Meteo: ");
  Serial.println(url);

  if (!http.begin(secureClient, url)) {
    Serial.println("Falha ao iniciar requisicao HTTPS.");
    return false;
  }

  const int httpCode = http.GET();
  if (httpCode != HTTP_CODE_OK) {
    Serial.print("Falha HTTP: ");
    Serial.println(httpCode);
    http.end();
    return false;
  }

  String payload = http.getString();

  JsonDocument doc;
  const DeserializationError error = deserializeJson(doc, payload);
  http.end();

  if (error) {
    Serial.print("Falha ao ler JSON: ");
    Serial.println(error.c_str());
    return false;
  }

  JsonObject hourly = doc["hourly"];
  JsonArray weatherCodes = hourly["weather_code"];
  JsonArray precipitation = hourly["precipitation"];
  JsonArray probabilities = hourly["precipitation_probability"];
  JsonArray windGusts = hourly["wind_gusts_10m"];

  const size_t available = min(
    min(weatherCodes.size(), precipitation.size()),
    min(probabilities.size(), windGusts.size())
  );
  const size_t count = min(maxSamples, available);

  for (size_t index = 0; index < count; ++index) {
    samples[index].weatherCode = weatherCodes[index] | 0;
    samples[index].precipitationMm = precipitation[index] | 0.0f;
    samples[index].precipitationProbability = probabilities[index] | 0;
    samples[index].windGustKmh = windGusts[index] | 0.0f;
  }

  *sampleCount = count;
  return count > 0;
}

void publishToUbidots(const RiskResult& risk, bool apiOk) {
  if (!reconnectMqtt()) {
    return;
  }

  char topic[96];
  snprintf(topic, sizeof(topic), "/v1.6/devices/%s", DEVICE_LABEL);

  JsonDocument payload;
  payload["storm_alert"] = risk.stormAlert ? 1 : 0;
  payload["storm_risk"] = risk.riskLevel;
  payload["weather_code"] = risk.triggerSample.weatherCode;
  payload["precipitation_mm"] = risk.triggerSample.precipitationMm;
  payload["wind_gust_kmh"] = risk.triggerSample.windGustKmh;
  payload["api_ok"] = apiOk ? 1 : 0;
  payload["wifi_rssi"] = WiFi.RSSI();

  char buffer[256];
  const size_t length = serializeJson(payload, buffer, sizeof(buffer));
  const bool published = mqttClient.publish(topic, buffer, length);

  Serial.print("Publicacao Ubidots ");
  Serial.println(published ? "OK" : "falhou");
  Serial.println(buffer);
}

void updateWeatherAndPublish() {
  startActivityBlink();

  ForecastSample samples[FORECAST_HOURS];
  size_t sampleCount = 0;
  latestApiOk = fetchForecast(samples, FORECAST_HOURS, &sampleCount);

  if (latestApiOk) {
    latestRisk = calculateStormRisk(samples, sampleCount, thresholds, previousAlertActive);
    previousAlertActive = latestRisk.stormAlert;
  } else {
    latestRisk.stormAlert = previousAlertActive;
    latestRisk.riskLevel = previousAlertActive ? 1 : 0;
  }

  Serial.print("Regiao: ");
  Serial.println(REGION_NAME);
  Serial.print("Risco: ");
  Serial.print(latestRisk.riskLevel);
  Serial.print(" | Alerta: ");
  Serial.println(latestRisk.stormAlert ? "ativo" : "inativo");

  publishToUbidots(latestRisk, latestApiOk);

  stopActivityBlink();
}

bool forceCheckRequested() {
  const unsigned long now = millis();
  const bool pressed = digitalRead(FORCE_CHECK_BUTTON_PIN) == LOW;

  if (pressed != forceButtonWasPressed && now - lastButtonChangeMs >= BUTTON_DEBOUNCE_MS) {
    lastButtonChangeMs = now;
    forceButtonWasPressed = pressed;
    return pressed;
  }

  return false;
}

void setup() {
  Serial.begin(115200);
  pinMode(BOARD_LED_PIN, OUTPUT);
  pinMode(ACTIVITY_LED_PIN, OUTPUT);
  pinMode(FORCE_CHECK_BUTTON_PIN, INPUT_PULLUP);

  latestRisk = RiskResult{0, false, 0, ForecastSample{0, 0.0f, 0, 0.0f}};

  xTaskCreatePinnedToCore(
    activityLedTask,
    "activity-led",
    1024,
    nullptr,
    1,
    nullptr,
    0
  );

  connectWifi();
  mqttClient.setServer(MQTT_SERVER, MQTT_PORT);
  mqttClient.setBufferSize(512);
  updateWeatherAndPublish();
  lastWeatherCheckMs = millis();
}

void loop() {
  updateBoardLedHeartbeat();

  connectWifi();
  reconnectMqtt();
  mqttClient.loop();

  const unsigned long now = millis();
  if (forceCheckRequested()) {
    Serial.println("Consulta forcada pelo botao em G14.");
    updateWeatherAndPublish();
    lastWeatherCheckMs = millis();
  } else if (now - lastWeatherCheckMs >= WEATHER_CHECK_INTERVAL_MS) {
    updateWeatherAndPublish();
    lastWeatherCheckMs = millis();
  }
}
