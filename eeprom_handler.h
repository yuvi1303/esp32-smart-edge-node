#ifndef EEPROM_HANDLER_H
#define EEPROM_HANDLER_H

#include <stdint.h>

extern uint16_t writeCount;

void eepromInit();
void eepromSave(float t, float h);

#endif
