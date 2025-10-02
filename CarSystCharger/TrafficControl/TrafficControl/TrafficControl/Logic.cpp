#include <avr/io.h>
#include <Arduino.h>
#include "Settings.h"
#include "UART.h"
#include "Timer.h"
#include "Logic.h"
#include "LocoPacket.h"

extern UART uart;

Charger::Charger(uint8_t addr, uint8_t pinEna, uint8_t pinServo, uint8_t pinCh) 
    : ina219(addr), voltage(0.0), current(0.0) {
    this->addr = addr;
    this->pinEna = pinEna;
    this->pinServo = pinServo;
    this->pinCh = pinCh;

    pinMode(pinEna, OUTPUT);
    pinMode(pinServo, OUTPUT);
    pinMode(pinCh, OUTPUT);
    digitalWrite(pinEna, HIGH);
    digitalWrite(pinServo, LOW);
    digitalWrite(pinCh, LOW);
}
