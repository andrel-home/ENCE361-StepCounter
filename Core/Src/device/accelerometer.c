#include "device/accelerometer.h"
#include "usart.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "stepcounter.h"


void AccelInit(void) {
    //Enables accelerometer 
    imu_lsm6ds_write_byte(CTRL1_XL, CTRL1_XL_HIGH_PERFORMANCE);
    imu_lsm6ds_write_byte(CTRL10_XL, CTRL10_C_ENABLE_PEDO); 
    imu_lsm6ds_write_byte(INT1_CTRL, INT1_CTRL_ENABLE);
}

uint16_t CalcStepCount() {
	uint8_t stepcountLow = imu_lsm6ds_read_byte(STEP_COUNTER_L);
	uint8_t stepcountHigh = imu_lsm6ds_read_byte(STEP_COUNTER_H);

	return (int16_t)(stepcountHigh << 8) | stepcountLow;
}

void ImuTakeStep() {
	// Check how many steps have been added to the imu since last int, and add that to the step counter
	static uint16_t currentSteps = 0;

	uint16_t imuStepcount = CalcStepCount();
	uint16_t addedSteps = imuStepcount - currentSteps;

	IncrementSteps(addedSteps);

	currentSteps = imuStepcount;

}


// Register the interrupt
void HAL_GPIO_EXTI_Rising_Callback(uint16_t GPIO_Pin) {
	if (GPIO_Pin & GPIO_PIN_10) {
		ImuTakeStep();
	}
}
