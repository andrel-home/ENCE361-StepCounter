#ifndef __USER_ADC_H
#define __USER_ADC_H

#include <stdint.h>

#include "gpio.h"

//Defines for Max and Min raw adc values
#define POTMETER_MAX 4095
#define POTMETER_MIN 114

#define JOYSTICK_X_MAX 3950
#define JOYSTICK_X_REST 2182
#define JOYSTICK_X_MIN 375

#define JOYSTICK_Y_MAX 4095
#define JOYSTICK_Y_REST 2130
#define JOYSTICK_Y_MIN 175

typedef enum {
	POTENTIOMETER,
	JOYSTICK_Y,
	JOYSTICK_X,
	NUM_ADC
} adc_t;

/**
 * Begin ADC on a set channel
 */
void StartADC();

//Return Raw ADC values for the various ADC inputes
int16_t GetJoystickRawX();
int16_t GetJoystickRawY();
int16_t GetPotMeterRaw();

//Returns Percentage displacement value for X and Y
int16_t GetJoystickX();
int16_t GetJoystickY();
uint8_t GetPotMeterPercent();

//Sends the raw joystick values to the serial debugger.
void SerialDebugJoystick(void);

#endif /*__USER_ADC_H */
