#include <Arduino.h>
#include <LocoNet.h>
#include "TrafficControl\Settings.h"
#include "TrafficControl\UART.h"
#include "TrafficControl\Shift_reg.h"
#include "TrafficControl\Timer.h"
#include "TrafficControl\Logic.h"
#include "TrafficControl\LocoPacket.h"
//#include "TrafficControl/Adafruit_INA219.h"
//#include "TrafficControl/Wire/src/Wire.h"
//extern "C" {
//#include "TrafficControl/Wire/src/utility/twi.h"
//}

UART uart;
Timer timer;
LocoPacket loco;

//Adafruit_INA219 ina219(0x40); // или просто Adafruit_INA219 ina219;

#define SLAVE_ADDR 0x12

void setup() {
	uart.print(PSTR("Init start"));
	//Wire.begin();                  // мастер (A4/A5)
	//Wire.setClock(100000);         // 100 кГц для стабильного старта
}

void loop() {
	//static uint8_t v = 0;
//
	//// отправка 1 байта слейву
	//Wire.beginTransmission(SLAVE_ADDR);
	//Wire.write(v);
	//Wire.endTransmission();        // без повторного START
	//v ^= 1;
//
	//delay(2);                      // короткая пауза
//
	//// чтение 1 байта ответа
	//if (Wire.requestFrom((uint8_t)SLAVE_ADDR, (uint8_t)1) == 1) {
		//uint8_t r = Wire.read();
		//Serial.print(F("RX="));
		//Serial.println(r);
	//}
//
	//delay(500);
}
