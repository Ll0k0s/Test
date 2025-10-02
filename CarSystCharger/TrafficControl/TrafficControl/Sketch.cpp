#include <Arduino.h>
#include "TrafficControl/Wire/Wire.h"
#include "TrafficControl/Adafruit_ina219.h"
#include "TrafficControl/Logic.h"

Adafruit_INA219 ina1(0x40);
Adafruit_INA219 ina2(0x41);
Adafruit_INA219 ina3(0x44);
Adafruit_INA219 ina4(0x45);

Charger charger1(0x40, 12, 5, 11);
Charger charger2(0x41, 4, 15, 17);
Charger charger3(0x44, 13, 2, 3);
Charger charger4(0x45, 16, 7, 10);


void setup() {
    Serial.begin(115200);
    while (!Serial) {
        // will pause Zero, Leonardo, etc until serial console opens
        delay(100);
    }

    pinMode(12, OUTPUT); //1 (PB4) - ena1
    pinMode(5, OUTPUT); //1 (PD5) - servo1
    pinMode(11, OUTPUT); //1 (PB3) - ch1
    digitalWrite(12, HIGH);
    digitalWrite(5, LOW);
    digitalWrite(11, LOW);

    pinMode(4, OUTPUT); //2 (PD4) - ena2
    pinMode(15, OUTPUT); //2 (PC1) - servo2
    pinMode(17, OUTPUT); //2 (PC3) - ch2
    digitalWrite(4, HIGH);
    digitalWrite(15, LOW);
    digitalWrite(17, LOW);

    pinMode(13, OUTPUT); //3 (PB5) - ena3
    pinMode(2, OUTPUT); //3 (PD2) servo3
    pinMode(3, OUTPUT); //3 (PD3) - ch3
    digitalWrite(13, LOW);
    digitalWrite(2, LOW);
    digitalWrite(3, LOW);

    pinMode(16, OUTPUT); //4 (PC2) - ena4
    pinMode(7, OUTPUT); //4 (PD7) - servo4
    pinMode(10, OUTPUT); //4 (PB2) - ch4
    digitalWrite(16, LOW);
    digitalWrite(7, LOW);
    digitalWrite(10, LOW);

    Serial.println("Hello1!");

    // Initialize the ina4.
    // By default the initialization will use the largest range (32V, 2A).  However
    // you can call a setCalibration function to change this range (see comments).
    while (! ina4.begin(&Wire)) {  // Адрес указан в конструкторе (0x45)
        Serial.println("Failed to find ina4 chip");
        delay(500);
    }
    // To use a slightly lower 32V, 1A range (higher precision on amps):
    // ina4.setCalibration_32V_1A();
    // Or to use a lower 16V, 400mA range (higher precision on volts and amps):
    ina4.setCalibration_16V_400mA();

    Serial.println("Measuring voltage and current with ina4 ...");
}

float cap = 0.000;

void loop() {
    delay(980);
    if (Wire.endTransmission() != 0) {
        Serial.println("ina4 not responding");
        return;
    }

    // Расчёт целевых величин
    float I = 1.0f * ina4.getCurrent_mA() - 0.9f;               // ток АКБ, A (знак: заряд +, разряд -)

    digitalWrite(7, HIGH);
    delay(20);
    float Vbat = ina4.getBusVoltage_V() - I  * ina4.getShuntVoltage_mV() / 1000.0f;
    digitalWrite(7, LOW);

    cap += I * 1/3600;

    // Пример вывода
    Serial.print("Vbat: "); Serial.print(Vbat, 3); Serial.print(" V\t");
    Serial.print("I: "); Serial.print(I, 3); Serial.print(" mA\t");
    Serial.print("CapMax: "); Serial.print(cap, 3); Serial.println(" mA*h");
}