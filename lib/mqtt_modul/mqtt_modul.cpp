#include "mqtt_modul.h"
#include "config.h"
#include <WiFi.h>
#include <PubSubClient.h>



// ── externe variabler ─────────────────────────────────────────────────────────
volatile bool system_aktiv = true;
volatile uint8_t lidar_modus = 0;
volatile bool motatt_melding_flagg = false;

// ── Interne objekter ──────────────────────────────────────────────────────────
static WiFiClient   wifiClient; 
static PubSubClient mqttClient(wifiClient);

// ── Interne hjelpefunksjoner ──────────────────────────────────────────────────
static void blink_led(int ganger, int varighet_ms) {
    for (int i = 0; i < ganger; i++) {
        digitalWrite(LED_PIN, HIGH);
        delay(varighet_ms);
        digitalWrite(LED_PIN, LOW);
        delay(varighet_ms);
    }
}

static void koble_til_wifi() {
    if (WiFi.status() == WL_CONNECTED) return;

    Serial.print("Kobler til WiFi: ");
    Serial.println(WIFI_SSID);

    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }

    Serial.println("\nWiFi tilkoblet. IP: ");
    Serial.println(WiFi.localIP());
}

static void mottatt_melding(char* topic, byte* melding, unsigned int lengde) {
    String tekst = "";
    for (unsigned int i = 0; i < lengde; i++) {
        tekst += (char)melding[i];
    }

    Serial.print("Mottatt på ");
    Serial.print(topic);
    Serial.print(": ");
    Serial.println(tekst);

    motatt_melding_flagg = true;

    //if (String(topic) == MQTT_TOPIC_SUB) {
    //   ; 
    //    }
}

static void koble_til_mqtt() {
    while (!mqttClient.connected()) {
        koble_til_wifi();

        Serial.print("Kobler til MQTT...");
        if (mqttClient.connect(MQTT_CLIENT_ID)) {
            Serial.println("tilkoblet.");
        //    mqttClient.subscribe(MQTT_TOPIC_SUB);

        } else {
            Serial.print("Feil, rc=");
            Serial.print(mqttClient.state());
            Serial.println(". Prøver igjen om 2 sekunder.");
            blink_led(3, 200);
            delay(2000);
        }
    }
}

// ── Offentlige funksjoner ─────────────────────────────────────────────────────
void mqtt_init() {
    pinMode(LED_PIN, OUTPUT);
    koble_til_wifi();
    mqttClient.setServer(MQTT_SERVER, MQTT_PORT);
    mqttClient.setCallback(mottatt_melding);
    koble_til_mqtt();
}

void mqtt_loop() {
    if (!mqttClient.connected()) {
        Serial.println("MQTT frakoblet. Prøver å koble til igjen...");
        koble_til_mqtt();
    }
    mqttClient.loop();
}

void mqtt_send_lat_int(float verdi) {
    if (!mqttClient.connected()) return;

    String payload = String(verdi, 6);

    mqttClient.publish(MQTT_TOPIC_PUB_LAT, payload.c_str());
    Serial.print("LAT: ");
    Serial.println(payload);
}
void mqtt_send_lon_int(float verdi) {
    if (!mqttClient.connected()) return;

    String payload = String(verdi, 6);

    mqttClient.publish(MQTT_TOPIC_PUB_LON, payload.c_str());
    Serial.print("LON: ");
    Serial.println(payload);
}

void mqtt_send_koordinater(float lat, float lon) {
    if (!mqttClient.connected()) return;

    String payload = "{";
    payload += "\"lat\": " + String(lat, 6) + ",";
    payload += "\"lon\": " + String(lon, 6);
    payload += "}";

    mqttClient.publish(MQTT_TOPIC_PUB_KOORDINATER, payload.c_str());
    Serial.print("Koordinater: ");
    Serial.println(payload);
}

void mqtt_send_hastighet_int(float verdi) {
    if (!mqttClient.connected()) return;

    String payload = String(verdi, 2);

    mqttClient.publish(MQTT_TOPIC_PUB_HASTIGHET, payload.c_str());
    Serial.print("Sendt fart: ");
    Serial.println(payload);
}