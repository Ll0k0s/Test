#include <Arduino.h>
#include <LocoNet.h>
#include "TrafficControl\Settings.h"
#include "TrafficControl\UART.h"
#include "TrafficControl\Shift_reg.h"
#include "TrafficControl\Timer.h"
#include "TrafficControl\Logic.h"
#include "TrafficControl\LocoPacket.h"
#include "TrafficControl/Adafruit_INA219.h"

UART uart;
Timer timer;
LocoPacket loco;

Adafruit_INA219 ina219(0x40); // или просто Adafruit_INA219 ina219;

static void i2c_bus_recover() {
	pinMode(A4, INPUT_PULLUP); // SDA (TWI0)
	pinMode(A5, INPUT_PULLUP); // SCL (TWI0)
	for(uint8_t i = 0; i < 9 && digitalRead(A4) == LOW; i++) {
		pinMode(A5, OUTPUT); digitalWrite(A5, LOW);  delayMicroseconds(5);
		pinMode(A5, INPUT_PULLUP);                   delayMicroseconds(5);
	}
	pinMode(A4, OUTPUT);     digitalWrite(A4, LOW);  delayMicroseconds(5);
	pinMode(A5, INPUT_PULLUP);                       delayMicroseconds(5);
	pinMode(A4, INPUT_PULLUP);                       delayMicroseconds(5);
}

static void ina219_init() {
	i2c_bus_recover();      // чтобы снять залипание после «тёплой» перезагрузки
	Wire.begin();           // мастер на TWI0: SDA=A4, SCL=A5
	// Wire.setClock(100000); // на время диагностики можно 100 кГц

	// обычный while до успеха
	while(!ina219.begin(&Wire)) {
		uart.print(PSTR("INA219 not found\n"));
		delay(200);
	}
	uart.print(PSTR("INA219 OK\n"));
}

static void ina219_readAndPrint() {
	float shunt_mV = ina219.getShuntVoltage_mV();
	float bus_V    = ina219.getBusVoltage_V();
	float current_mA = ina219.getCurrent_mA();
	float power_mW = ina219.getPower_mW();

	uart.print(PSTR("INA219: V=%.2fV I=%.1fmA P=%.0fmW Vsh=%.2fmV\n"),
	bus_V, current_mA, power_mW, shunt_mV);
}


void setup() {
    Serial.begin(9600);
    LocoNet.init(9);
    uart.print(PSTR("Test Board %d\n"), ADDR_BOARD);
    //loco.send_B2_hello();

    uart.print(PSTR("Initializing INA219...\n"));
//	ina219_init();
	
	//ina219.setCalibration_32V_2A();  // Настройка по умолчанию (32 В, до 2 А)
}

void loop() {
    //uart.read();
    //loco.read();
//
    //if (timer.ena_timer_1Hz) {
		//uart.print(PSTR("check\n"));
        //logic_timer_1Hz();
//
    //float shuntvoltage_mV = ina219.getShuntVoltage_mV();
    //float busvoltage_V    = ina219.getBusVoltage_V();
    //float loadvoltage_V   = busvoltage_V + (shuntvoltage_mV / 1000.0f);
    //float current_mA      = ina219.getCurrent_mA();
    //float power_mW        = ina219.getPower_mW();
//
    //// Вывод результатов
    //uart.print(PSTR("Bus Voltage: %d V\n"), busvoltage_V);
    //uart.print(PSTR("Shunt Voltage: %d mV\n"), shuntvoltage_mV);
    //uart.print(PSTR("Load Voltage:  %d V\n"), loadvoltage_V);
    //uart.print(PSTR("Current:       %d mA\n"), current_mA);
    //uart.print(PSTR("Power:         %d mW\n"), power_mW);
    //uart.print(PSTR("\n"));
//
        //timer.ena_timer_1Hz = false;
    //}
}