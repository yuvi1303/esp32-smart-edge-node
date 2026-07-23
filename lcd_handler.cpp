#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include "lcd_handler.h"
#include "wifi_handler.h"
#include "eeprom_handler.h"

#define LCD_ADDR 0x27
#define LCD_COLS 16
#define LCD_ROWS 2

LiquidCrystal_I2C lcd(LCD_ADDR, LCD_COLS, LCD_ROWS);
int lcdPage = 0;

extern uint16_t writeCount;
extern bool wifiConnected;

void scanI2C() {
  Serial.println("\n[I2C] Scanning bus...");
  int found = 0;
  for (byte addr = 1; addr < 127; addr++) {
    Wire.beginTransmission(addr);
    byte err = Wire.endTransmission();
    if (err == 0) {
      Serial.print("[I2C] Device found at address 0x");
      if (addr < 16) Serial.print("0");
      Serial.println(addr, HEX);
      found++;
    }
  }
  Serial.print("[I2C] Scan complete. Devices found: ");
  Serial.println(found);
}

void lcdInit() {
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0); lcd.print("Smart Edge Node");
  lcd.setCursor(0, 1); lcd.print("Booting...");
}

void lcdUpdate(float t, float h) {
  lcd.clear();
  if (lcdPage == 0) {
    lcd.setCursor(0, 0); lcd.print("Temp: "); lcd.print(t, 1); lcd.print(" C");
    lcd.setCursor(0, 1); lcd.print("Hum:  "); lcd.print(h, 1); lcd.print(" %");
  } else {
    lcd.setCursor(0, 0); lcd.print("WiFi: "); lcd.print(wifiConnected ? "Online" : "Offline");
    lcd.setCursor(0, 1); lcd.print("Writes: "); lcd.print(writeCount);
  }
  lcdPage = 1 - lcdPage;
}
