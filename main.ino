#include <Wire.h>
#include <DHT.h>
#include "lcd_handler.h"
#include "eeprom_handler.h"
#include "wifi_handler.h"

#define DHT_PIN  15
#define DHT_TYPE DHT22

const unsigned long SENSOR_INTERVAL = 3000;
const unsigned long LCD_INTERVAL    = 2000;
const unsigned long HTTP_INTERVAL   = 10000;

unsigned long lastSensor = 0, lastLCD = 0, lastHTTP = 0;

DHT dht(DHT_PIN, DHT_TYPE);

float temp = 0, hum = 0;
extern uint16_t writeCount;
extern bool wifiConnected;

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println("== Smart Edge Processing Node booting ==");
  Wire.begin(21, 22);
  scanI2C();
  lcdInit();
  eepromInit();
  dht.begin();
  wifiConnect();
  Serial.println("\n== Boot complete. Telemetry loop starting ==\n");
}

void loop() {
  unsigned long now = millis();
  if (now - lastSensor >= SENSOR_INTERVAL) {
    lastSensor = now;
    float h = dht.readHumidity();
    float t = dht.readTemperature();
    if (!isnan(t) && !isnan(h)) {
      temp = t; hum = h;
      Serial.print("[SENSOR] temp_C="); Serial.print(temp, 1);
      Serial.print(" hum_pct="); Serial.println(hum, 1);
      eepromSave(temp, hum);
    }
  }
  if (now - lastLCD >= LCD_INTERVAL) {
    lastLCD = now;
    lcdUpdate(temp, hum);
  }
  if (now - lastHTTP >= HTTP_INTERVAL) {
    lastHTTP = now;
    httpPost(temp, hum);
  }
}
