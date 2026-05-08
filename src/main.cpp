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


float nmeaTilDesimal(float nmeaVerdi, char retning) {
  int grader = (int)(nmeaVerdi / 100);
  float minutter = nmeaVerdi - (grader * 100);

  float desimal = grader + (minutter / 60.0);

  if (retning == 'S' || retning == 'W') {
    desimal = -desimal;
  }

  return desimal;
}

void setup() {
  Serial.begin(115200);
  delay(2000);

  Serial.println("Starter GPS på ESP32");

  GPSSerial.begin(9600, SERIAL_8N1, GPS_RX_PIN, GPS_TX_PIN);

  GPS.begin(9600);

  GPS.sendCommand(PMTK_SET_NMEA_OUTPUT_RMCGGA);
  GPS.sendCommand(PMTK_SET_NMEA_UPDATE_5HZ);

  delay(1000);

  mqtt_init();
}

void loop() {
  mqtt_loop();
  char c = GPS.read();

  if (GPS.newNMEAreceived()) {
    if (!GPS.parse(GPS.lastNMEA())) {
      return;
    }
  }

  if (millis() - timer > 1000) {
    timer = millis();

    if (GPS.fix) {

      float latDesimal = nmeaTilDesimal(GPS.latitude, GPS.lat);
      float lonDesimal = nmeaTilDesimal(GPS.longitude, GPS.lon);

      mqtt_send_koordinater(latDesimal, lonDesimal);


      float kmh = GPS.speed * 1.852;

      speedBuffer[speedIndex] = kmh;
      speedIndex = (speedIndex + 1) % 5;

      float speedAvg = 0;
      for (int i = 0; i < 5; i++) {
        speedAvg += speedBuffer[i];
      }
      speedAvg /= 5.0;

      mqtt_send_hastighet_int(speedAvg);
    } else {
      Serial.println("Finner ikke GPS-fix");
    }
  }
}