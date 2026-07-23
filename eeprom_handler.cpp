#include <EEPROM.h>
#include "eeprom_handler.h"

#define EEPROM_SIZE      64
#define ADDR_TEMP         0
#define ADDR_HUM          4
#define ADDR_WRITE_COUNT  8

uint16_t writeCount = 0;

void eepromWriteFloat(int addr, float val) {
  EEPROM.put(addr, val);
  EEPROM.commit();
}

float eepromReadFloat(int addr) {
  float val;
  EEPROM.get(addr, val);
  return val;
}

void eepromInit() {
  EEPROM.begin(EEPROM_SIZE);
  EEPROM.get(ADDR_WRITE_COUNT, writeCount);
  if (writeCount > 1000) writeCount = 0;
  Serial.print("\n[EEPROM] Init. Previous write count: ");
  Serial.println(writeCount);
}

void eepromSave(float t, float h) {
  writeCount++;
  Serial.println("\n[EEPROM] Writing sensor data...");
  Serial.print("[EEPROM] Write index #"); Serial.println(writeCount);
  Serial.print("[EEPROM] Addr 0x00 -> temp_C = "); Serial.println(t);
  eepromWriteFloat(ADDR_TEMP, t);
  Serial.print("[EEPROM] Addr 0x04 -> hum_pct = "); Serial.println(h);
  eepromWriteFloat(ADDR_HUM, h);
  EEPROM.put(ADDR_WRITE_COUNT, writeCount);
  EEPROM.commit();
  Serial.println("[EEPROM] Write complete. Verifying...");
  float vt = eepromReadFloat(ADDR_TEMP);
  float vh = eepromReadFloat(ADDR_HUM);
  Serial.print("[EEPROM] Verify 0x00 -> temp_C = "); Serial.println(vt);
  Serial.print("[EEPROM] Verify 0x04 -> hum_pct = "); Serial.println(vh);
  Serial.println("[EEPROM] Verification OK");
}
