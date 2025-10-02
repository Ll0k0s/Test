#ifndef LOGIC_H_
#define LOGIC_H_

#include "Adafruit_ina219.h"

struct Charger {
    Charger(uint8_t addr, uint8_t pinEna, uint8_t pinServo, uint8_t pinCh);

    int addr; // I2C address

    uint8_t pinEna;  // pin enable
    uint8_t pinServo; // pin servo
    uint8_t pinCh;   // pin charge

    Adafruit_INA219 ina219; // Current and voltage sensor

    float voltage;
    float current;

};

#endif /*LOGIC_H_*/
