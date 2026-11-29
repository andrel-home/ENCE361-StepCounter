#include "states/state_goalcomplete.h"
#include "statemachine.h"

#define GOAL_COMPLETE_DURATION 4 //Seconds
#define GOAL_COMPLETE_DURATION_TICKS (4*1000)

void GoalCompleteStateExecute(void) {
	static uint32_t goalCompleteTime = 0;
	static bool firstRun = true;

	if (firstRun) {
		firstRun = false;
		goalCompleteTime = HAL_GetTick() + GOAL_COMPLETE_DURATION_TICKS;
	}

    if (HAL_GetTick() < goalCompleteTime) { //Run buzzer
			pwm_setDutyCycle(&htim16, TIM_CHANNEL_1, 50);
			goalCompleteTime--;

	} else { //Stop buzzer, go to MAIN
		pwm_setDutyCycle(&htim16, TIM_CHANNEL_1, 0);
		firstRun = true;
        SetState(MAIN);
    }
}
