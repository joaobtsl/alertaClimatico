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

// Sensor RDL
static const int RDL_ANALOG_PIN = 34;
static const int RDL_DIGITAL_PIN = 26;
static const bool RDL_DIGITAL_ACTIVE_LOW = true;
static const bool RDL_DIGITAL_USE_PULLUP = true;
static const int RDL_ADC_MAX = 4095;
static const int RDL_RAW_DRY = 4095;
static const int RDL_RAW_WET = 0;
static const float RAIN_DETECTED_PERCENT = 5.0f;

// Hardware
#ifndef LED_BUILTIN
#define LED_BUILTIN 2
#endif

static const int BOARD_LED_PIN = LED_BUILTIN;
static const int ACTIVITY_LED_PIN = 2;
static const int FORCE_CHECK_BUTTON_PIN = 14;

// Intervalos
static const unsigned long SENSOR_READ_INTERVAL_MS = 15UL * 60UL * 1000UL;
static const unsigned long MQTT_RECONNECT_INTERVAL_MS = 5000UL;
static const unsigned long BOARD_LED_BLINK_INTERVAL_MS = 1000UL;
static const unsigned long ACTIVITY_LED_BLINK_INTERVAL_MS = 150UL;
static const unsigned long BUTTON_DEBOUNCE_MS = 50UL;

// Limites de risco por intensidade de chuva do sensor RDL.
static const float ATTENTION_RAIN_PERCENT = 20.0f;
static const float ALERT_RAIN_PERCENT = 50.0f;
static const float CRITICAL_RAIN_PERCENT = 80.0f;

#endif
