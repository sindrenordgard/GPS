#pragma once


// ── WiFi ──────────────────────────────────────────────────────────────────────
#define WIFI_SSID       "KINE"
#define WIFI_PASSWORD   "Lars1111"

// ── MQTT ──────────────────────────────────────────────────────────────────────
#define MQTT_SERVER     "192.168.137.119"
#define MQTT_PORT       1884
#define MQTT_CLIENT_ID  "ESP32_GPS"
//__ MQTT Topics ───────────────────────────────────────────────────────────────
#define MQTT_TOPIC_PUB_LAT  "nr2/lat"
#define MQTT_TOPIC_PUB_LON  "nr2/lon"
#define MQTT_TOPIC_PUB_KOORDINATER "nr2/koordinater"
#define MQTT_TOPIC_PUB_HASTIGHET "nr2/hastighet"

// ── Hardware ──────────────────────────────────────────────────────────────────
#define LED_PIN       2
#define GPS_RX_PIN    32 //gul/grønn
#define GPS_TX_PIN    33 //Hvit