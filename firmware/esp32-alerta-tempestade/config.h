#ifndef CONFIG_H
#define CONFIG_H

// Wi-Fi
static const char* WIFI_SSID = "Fazenda Penedo";
static const char* WIFI_PASSWORD = "J25104664";

// Ubidots
static const char* UBIDOTS_TOKEN = "BBUS-XaaVDvXD0iqQk0uWkrFZ6GmqOU2BIg";
static const char* DEVICE_LABEL = "esp32-alerta-tempestade";
static const char* MQTT_SERVER = "industrial.api.ubidots.com";
static const int MQTT_PORT = 1883;

// Regiao monitorada: exemplo Sao Paulo/SP.
static const char* REGION_NAME = "Sao Paulo - SP";
static const double LATITUDE = -23.55052;
static const double LONGITUDE = -46.63331;
static const char* TIMEZONE = "America%2FSao_Paulo";

// Hardware
static const int LED_PIN = 2;
static const int BUZZER_PIN = 27;
static const int SILENCE_BUTTON_PIN = 14;

// Intervalos
static const unsigned long WEATHER_CHECK_INTERVAL_MS = 10UL * 60UL * 1000UL;
static const unsigned long MQTT_RECONNECT_INTERVAL_MS = 5000UL;
static const unsigned long BUZZER_SILENCE_MS = 10UL * 60UL * 1000UL;
static const unsigned long ALERT_BLINK_INTERVAL_MS = 500UL;
static const unsigned long CRITICAL_BLINK_INTERVAL_MS = 150UL;
static const unsigned long BUZZER_BEEP_INTERVAL_MS = 700UL;

// Janela de previsao consultada na API.
static const size_t FORECAST_HOURS = 12;

// Limites de risco.
static const float MODERATE_RAIN_MM = 2.5f;
static const float HEAVY_RAIN_MM = 7.5f;
static const int HIGH_PRECIPITATION_PROBABILITY = 75;
static const float STRONG_WIND_GUST_KMH = 50.0f;
static const float CRITICAL_WIND_GUST_KMH = 70.0f;

#endif
