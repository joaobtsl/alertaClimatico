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
#ifndef LED_BUILTIN
#define LED_BUILTIN 2
#endif

static const int BOARD_LED_PIN = LED_BUILTIN;
static const int ACTIVITY_LED_PIN = 2;
static const int FORCE_CHECK_BUTTON_PIN = 14;

// Intervalos
static const unsigned long WEATHER_CHECK_INTERVAL_MS = 15UL * 60UL * 1000UL;
static const unsigned long MQTT_RECONNECT_INTERVAL_MS = 5000UL;
static const unsigned long BOARD_LED_BLINK_INTERVAL_MS = 1000UL;
static const unsigned long ACTIVITY_LED_BLINK_INTERVAL_MS = 150UL;
static const unsigned long BUTTON_DEBOUNCE_MS = 50UL;

// Janela de previsao consultada na API.
static const size_t FORECAST_HOURS = 12;

// Limites de risco.
static const float MODERATE_RAIN_MM = 2.5f;
static const float HEAVY_RAIN_MM = 7.5f;
static const int HIGH_PRECIPITATION_PROBABILITY = 75;
static const float STRONG_WIND_GUST_KMH = 50.0f;
static const float CRITICAL_WIND_GUST_KMH = 70.0f;

#endif
