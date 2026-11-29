#include "app.h"

static uint32_t machineNextRun = 0;
static uint32_t buttonNextRun = 0;
static uint32_t joystickNextRun = 0;
static uint32_t oledNextRun = 0;


void AppMain(void) {
	AppInit();

	machineNextRun = HAL_GetTick() + MACHINE_PERIOD_TICKS;
	buttonNextRun = HAL_GetTick() + BUTTON_PERIOD_TICKS;
	joystickNextRun = HAL_GetTick() + JOYSTICK_PERIOD_TICKS;
	oledNextRun = HAL_GetTick() + OLED_PERIOD_TICKS;

	while(1)
	{
		uint32_t ticks = HAL_GetTick();

		if(ticks > machineNextRun) { //Statemachine Task
			StatemachineTaskExecute();
			machineNextRun += MACHINE_PERIOD_TICKS;
		}

		if (ticks > buttonNextRun) { //Button Task
			ButtonsTaskExecute();
			buttonNextRun += BUTTON_PERIOD_TICKS;
		}

		if (ticks > joystickNextRun) { //Joystick Task
			JoystickTaskExecute();
			joystickNextRun += JOYSTICK_PERIOD_TICKS;
		}

		if (ticks > oledNextRun) { //Oled Task
			OledTaskExecute();
			oledNextRun += OLED_PERIOD_TICKS;
		}


	}
}

void AppInit(void) {
	ButtonsTaskInit();
	OledTaskInit();
	AccelInit();
}

