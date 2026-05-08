#include <Adafruit_GPS.h>
#include <Arduino.h>
#include "mqtt_modul.h"
#include "config.h"

// ESP32 UART2
HardwareSerial GPSSerial(2);

Adafruit_GPS GPS(&GPSSerial);

uint32_t timer = 0;

float speedBuffer[5] = {0, 0, 0, 0, 0};
int speedIndex = 0;

void setup() {
  Serial.begin(115200);
  delay(2000);

  Serial.println("Starter GPS på ESP32");

  GPSSerial.begin(9600, SERIAL_8N1, GPS_RX_PIN, GPS_TX_PIN);

  GPS.begin(9600);

  GPS.sendCommand(PMTK_SET_NMEA_OUTPUT_RMCGGA);
  GPS.sendCommand(PMTK_SET_NMEA_UPDATE_5HZ);

  delay(1000);
}

void loop() {
  char c = GPS.read();

  if (GPS.newNMEAreceived()) {
    if (!GPS.parse(GPS.lastNMEA())) {
      return;
    }
  }

  if (millis() - timer > 200) {
    timer = millis();

    if (GPS.fix) {
      int latDeg = (int)(GPS.latitude / 100);
      float latMin = GPS.latitude - (latDeg * 100);

      int lonDeg = (int)(GPS.longitude / 100);
      float lonMin = GPS.longitude - (lonDeg * 100);

      Serial.print("Breddegrad og Lengdegrad: ");
      Serial.print(latDeg);
      Serial.print(" ");
      Serial.print(latMin, 6);
      Serial.print(GPS.lat);
      Serial.print(" ");
      Serial.print(lonDeg);
      Serial.print(" ");
      Serial.print(lonMin, 6);
      Serial.println(GPS.lon);

      float kmh = GPS.speed * 1.852;

      speedBuffer[speedIndex] = kmh;
      speedIndex = (speedIndex + 1) % 5;

      float speedAvg = 0;
      for (int i = 0; i < 5; i++) {
        speedAvg += speedBuffer[i];
      }
      speedAvg /= 5.0;

      Serial.print("Hastighet: ");
      Serial.print(speedAvg, 1);
      Serial.println(" km/t");

      Serial.print("Satellitter: ");
      Serial.println(GPS.satellites);
    } else {
      Serial.println("Finner ikke GPS-fix");
    }
  }
}