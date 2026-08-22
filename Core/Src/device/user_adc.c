#include "device/user_adc.h"
#include <stdio.h>
#include <string.h>
#include "adc.h"
#include "usart.h"

typedef struct
{
	ADC_HandleTypeDef* hadc;
	uint16_t startIndex;
	uint16_t length;
} adc_config_t;


static uint16_t raw_adc[NUM_ADC];
static char debugTextX[50];
static char debugTextY[50];

void StartADC()
{
	HAL_ADC_Start_DMA(&hadc1, (uint32_t*)(raw_adc), NUM_ADC);
}

int16_t GetPotMeterRaw() {
	return raw_adc[POTENTIOMETER];
}

int16_t GetJoystickRawX() { //Returns raw ADC value for X
	return raw_adc[JOYSTICK_X];
}

int16_t GetJoystickRawY() { //Return raw ADC value for Y
	return raw_adc[JOYSTICK_Y];
}

uint8_t GetPotMeterPercent() {
	uint16_t value = GetPotMeterRaw();
	uint16_t range = POTMETER_MAX - POTMETER_MIN;
	uint8_t percent = (100 * (value - POTMETER_MIN) / range);

	//Ensure value does not exceed 100
	if (percent > 100)
		return 100;
	else if (percent < 0)
		return 0;

	return percent;
} 

int16_t GetJoystickX() {
	int16_t value = GetJoystickRawX();
	int16_t range = 1;
	
	if (value > JOYSTICK_X_REST) { //Postive displacment
		range = JOYSTICK_X_MAX - JOYSTICK_X_REST;

	} else if (value < JOYSTICK_X_REST) { //Negative displacement
		range = JOYSTICK_X_REST - JOYSTICK_X_MIN;
	}

	int16_t result = (100 * (value - JOYSTICK_X_REST)/range);

	//Ensure value does not exceed 100
	if (result >= 100) {
		result = 100;
	} else if (result <= -100) {
		result = -100;
	}

	return result;
}

int16_t GetJoystickY() {
	int16_t value = GetJoystickRawY();
	int16_t range = 1;

	if (value > JOYSTICK_Y_REST) { //Postive displacment
		range = JOYSTICK_Y_MAX - JOYSTICK_Y_REST;

	} else if (value < JOYSTICK_Y_REST) { //Negative displacement
		range = JOYSTICK_Y_REST - JOYSTICK_Y_MIN;
	}

	int16_t result = (100 * (value - JOYSTICK_Y_REST)/range);

	//Ensure value does not exceed 100
	if (result >= 100) {
		result = 100;
	} else if (result <= -100) {
		result = -100;
	}

	return result;
}

void SerialDebugJoystick(void)
{
	snprintf(debugTextY, sizeof(debugTextY), "Raw Joystick Y value: [%d] \r\n", GetJoystickRawY());
	snprintf(debugTextX, sizeof(debugTextX), "Raw Joystick X value: [%d] \r\n", GetJoystickRawX());

	HAL_UART_Transmit(&huart2, (uint8_t*)debugTextX, strlen(debugTextX), HAL_MAX_DELAY);
	HAL_UART_Transmit(&huart2, (uint8_t*)debugTextY, strlen(debugTextY), HAL_MAX_DELAY);
}
