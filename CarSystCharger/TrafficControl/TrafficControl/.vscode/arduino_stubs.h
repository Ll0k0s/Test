// Arduino stubs for IntelliSense
// This file helps VS Code IntelliSense recognize Arduino global objects

#ifndef ARDUINO_STUBS_H
#define ARDUINO_STUBS_H

#include <Arduino.h>
#include <HardwareSerial.h>

// Declare global Serial object
#if defined(HAVE_HWSERIAL0)
extern HardwareSerial Serial;
#endif

#if defined(HAVE_HWSERIAL1)
extern HardwareSerial Serial1;
#endif

#if defined(HAVE_HWSERIAL2)
extern HardwareSerial Serial2;
#endif

#if defined(HAVE_HWSERIAL3)
extern HardwareSerial Serial3;
#endif

#endif // ARDUINO_STUBS_H
