#include <Arduino.h>
#include <PubSubClient.h>
#include <WiFi.h>
#include <WiFiClient.h>
#include <stdio.h>

#include "RiskLogic.h"
#include "config.h"

WiFiClient mqttWifiClient;
PubSubClient mqttClient(mqttWifiClient);

bool previousAlertActive = false;
RiskResult latestRisk;
unsigned long lastSensorReadMs = 0;
unsigned long lastMqttReconnectAttemptMs = 0;
unsigned long lastBoardBlinkMs = 0;
unsigned long lastButtonChangeMs = 0;
bool boardLedState = false;
bool forceButtonWasPressed = false;
volatile bool activityBlinkEnabled = false;

RiskThresholds thresholds = {
  ATTENTION_RAIN_PERCENT,
  ALERT_RAIN_PERCENT,
  CRITICAL_RAIN_PERCENT
};

float clampPercent(float value) {
  if (value < 0.0f) {
    return 0.0f;
  }
  if (value > 100.0f) {
    return 100.0f;
  }
  return value;
}

float rainPercentFromRaw(int raw) {
  const float denominator = static_cast<float>(RDL_RAW_WET - RDL_RAW_DRY);
  if (denominator == 0.0f) {
    return 0.0f;
  }

  const float percent = (static_cast<float>(raw - RDL_RAW_DRY) * 100.0f) / denominator;
  return clampPercent(percent);
}

bool readRdlDigitalRain() {
  if (RDL_DIGITAL_PIN < 0) {
    return false;
  }

  const int value = digitalRead(RDL_DIGITAL_PIN);
  return RDL_DIGITAL_ACTIVE_LOW ? value == LOW : value == HIGH;
}

RainSensorSample readRainSensor() {
  RainSensorSample sample;
  sample.rainRaw = analogRead(RDL_ANALOG_PIN);
  sample.rainPercent = rainPercentFromRaw(sample.rainRaw);
  sample.sensorOk = sample.rainRaw >= 0 && sample.rainRaw <= RDL_ADC_MAX;
  sample.rainDetected = sample.sensorOk &&
                        (sample.rainPercent >= RAIN_DETECTED_PERCENT || readRdlDigitalRain());
  return sample;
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

void publishToUbidots(const RiskResult& risk) {
  if (reconnectMqtt() == false) {
    return;
  }

  char topic[96];
  snprintf(topic, sizeof(topic), "/v1.6/devices/%s", DEVICE_LABEL);

  const RainSensorSample& sample = risk.triggerSample;
  char buffer[256];
  const int length = snprintf(
    buffer,
    sizeof(buffer),
    "{\"storm_alert\":%d,\"storm_risk\":%d,\"rain_raw\":%d,\"rain_percent\":%.1f,\"rain_detected\":%d,\"sensor_ok\":%d,\"wifi_rssi\":%ld}",
    risk.stormAlert ? 1 : 0,
    risk.riskLevel,
    sample.rainRaw,
    sample.rainPercent,
    sample.rainDetected ? 1 : 0,
    sample.sensorOk ? 1 : 0,
    static_cast<long>(WiFi.RSSI())
  );

  if (length < 0 || length >= static_cast<int>(sizeof(buffer))) {
    Serial.println("Payload Ubidots excedeu o buffer.");
    return;
  }

  const bool published = mqttClient.publish(topic, buffer, static_cast<unsigned int>(length));

  Serial.print("Publicacao Ubidots ");
  Serial.println(published ? "OK" : "falhou");
  Serial.println(buffer);
}

void updateRainAndPublish() {
  startActivityBlink();

  RainSensorSample samples[] = {readRainSensor()};
  latestRisk = calculateStormRisk(samples, 1, thresholds, previousAlertActive);
  previousAlertActive = latestRisk.stormAlert;

  const RainSensorSample& sample = latestRisk.triggerSample;
  Serial.print("Sensor RDL raw: ");
  Serial.print(sample.rainRaw);
  Serial.print(" | chuva: ");
  Serial.print(sample.rainPercent, 1);
  Serial.print("% | detectada: ");
  Serial.print(sample.rainDetected ? "sim" : "nao");
  Serial.print(" | sensor: ");
  Serial.println(sample.sensorOk ? "ok" : "falha");
  Serial.print("Risco: ");
  Serial.print(latestRisk.riskLevel);
  Serial.print(" | Alerta: ");
  Serial.println(latestRisk.stormAlert ? "ativo" : "inativo");

  publishToUbidots(latestRisk);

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
  pinMode(RDL_ANALOG_PIN, INPUT);
  if (RDL_DIGITAL_PIN >= 0) {
    pinMode(RDL_DIGITAL_PIN, RDL_DIGITAL_USE_PULLUP ? INPUT_PULLUP : INPUT);
  }
  analogReadResolution(12);

  latestRisk = RiskResult{0, false, 0, RainSensorSample{0, 0.0f, false, false}};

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
  updateRainAndPublish();
  lastSensorReadMs = millis();
}

void loop() {
  updateBoardLedHeartbeat();

  connectWifi();
  reconnectMqtt();
  mqttClient.loop();

  const unsigned long now = millis();
  if (forceCheckRequested()) {
    Serial.print("Leitura forcada pelo botao no GPIO ");
    Serial.println(FORCE_CHECK_BUTTON_PIN);
    updateRainAndPublish();
    lastSensorReadMs = millis();
  } else if (now - lastSensorReadMs >= SENSOR_READ_INTERVAL_MS) {
    updateRainAndPublish();
    lastSensorReadMs = millis();
  }
}
