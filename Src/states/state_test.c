#include "states/state_test.h"

#include <stdlib.h>
#include <math.h>

//Defines for increasing steps via Joystick
#define TEST_MODE_CONSTANT_INCR_THRESHOLD 5

#define TEST_MODE_LINEAR_INCR_THRESHOLD 70

#define TEST_MODE_GOAL_INCR_BOUND 10

#define MAX_TEST_MODE_UPDATE_DELTA_TICKS 1000.0
#define MIN_TEST_MODE_UPDATE_DELTA_TICKS 50.0

#define TEST_MODE_MAX_GOAL_PERCENT_INCREASE 2.

static int testModeUpdatePeriodTicks = MAX_TEST_MODE_UPDATE_DELTA_TICKS;


// The amount of steps to add based on the displacement of joystick Y in test mode
int16_t StepsFromJoystick() {
	int16_t joystickY = GetJoystickY();
	uint16_t joystickMag = abs(joystickY);

	// -1 if down, +1 if up
	int8_t joystickDir = -joystickY/joystickMag;
	uint16_t resultMag = 0;

	// Set speed of updates
	testModeUpdatePeriodTicks = MAX_TEST_MODE_UPDATE_DELTA_TICKS
			- fmin((float)joystickMag/50., 1) * (MAX_TEST_MODE_UPDATE_DELTA_TICKS - MIN_TEST_MODE_UPDATE_DELTA_TICKS);


	if (TEST_MODE_CONSTANT_INCR_THRESHOLD <= joystickMag  && joystickMag <= TEST_MODE_LINEAR_INCR_THRESHOLD) {
		resultMag = 1;
	} else if (joystickMag > TEST_MODE_LINEAR_INCR_THRESHOLD) {
		// Increment by 20% of the step goal at 100% displacement of the joystick using straight line equation
		float percentIncrease = ((float)((TEST_MODE_MAX_GOAL_PERCENT_INCREASE - 1) * (joystickMag - TEST_MODE_LINEAR_INCR_THRESHOLD))
				/ (float)((100 - TEST_MODE_LINEAR_INCR_THRESHOLD)) + 1) / 100;
		resultMag = GetGoal() * percentIncrease;
	}

	int16_t result = resultMag * joystickDir;

	// Can't increment beyond bounds
	int32_t finalStepCount = result + GetSteps();
	if (finalStepCount <= 0)
		return 0 - GetSteps();
	else if (finalStepCount >= (GetGoal() - TEST_MODE_GOAL_INCR_BOUND))
		return (GetGoal() - TEST_MODE_GOAL_INCR_BOUND) - GetSteps();

	return result;
}

void JoystickTestMode() {
	static uint32_t lastRun = 0;
	int16_t addSteps = StepsFromJoystick();
	if (HAL_GetTick() - lastRun > testModeUpdatePeriodTicks) {
		IncrementSteps(addSteps);
		lastRun = HAL_GetTick();
	}
}

void TestStateExecute(void) {
	//Check exitting TEST
	if (buttons_detectDoublePress(DOWN)) {
		SetState(MAIN);
	}

    JoystickTestMode();

}

