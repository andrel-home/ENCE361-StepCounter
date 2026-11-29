#include "states/state_setgoal.h"

#define GOAL_SET_INCREMENT 250


void SetGoalStateExecute(void) {
    SetGoalValue();
}

void SetGoalValue(void) {


	uint16_t setGoalValue = (int)(GOAL_RANGE * GetPotMeterPercent() / 100)
					/ GOAL_SET_INCREMENT  * GOAL_SET_INCREMENT + GOAL_MIN;
	
	SetNewGoal(setGoalValue);
	
	switch (JoystickCheckLongPress()) {
		case LONG_PRESS:
			ConfirmNewGoal();
			SetState(MAIN);
			break;

		case SHORT_PRESS:
			SetState(MAIN);
			break;

		case NO_PRESS:
			break;
	}

}
