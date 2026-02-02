// -----------------------------------------------------------------------------------
// non-volatile storage (default/built-in)

#include "NV_EEPROM.h"

#if !defined(ARDUINO_ARDUINO_NANO33BLE) && !defined(ARDUINO_ARCH_SAMD) && !defined(ARDUINO_ARCH_MBED_RP2040)

  #include "EEPROM.h"
  
  #if defined(E2END)

    bool NonVolatileStorageEEPROM::init(uint16_t size, bool cacheEnable, uint16_t wait, bool checkEnable, TwoWire* wire, uint8_t address) {
      // setup size, cache, etc.
      NonVolatileStorage::init(size, cacheEnable, wait, checkEnable, wire, address);
      #if defined(ARDUINO_ARCH_RP2040)
        EEPROM.begin(size);
      #endif
      return true;
    }

    void NonVolatileStorageEEPROM::poll(bool disableInterrupts) {
      NonVolatileStorage::poll(disableInterrupts);
      #if defined(ARDUINO_ARCH_RP2040)
        if (NonVolatileStorage::committed() && needCommit) {
          noInterrupts();
          if (EEPROM.commit()) {
            needCommit = false;
          }
          interrupts();
        }
      #endif
    }

    bool NonVolatileStorageEEPROM::committed() {
      return NonVolatileStorage::committed();
    }

    uint8_t NonVolatileStorageEEPROM::readFromStorage(uint16_t i) {
      return EEPROM.read(i);
    }

    void NonVolatileStorageEEPROM::writeToStorage(uint16_t i,  uint8_t j) {
      EEPROM.write(i, j);
      needCommit = true;
    }
  #endif

#endif