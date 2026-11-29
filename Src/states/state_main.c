#include "states/state_main.h"

void MainStateExecute(void) {
    CheckScreenTransition();
    CheckGoalComplete();

    // Adds 7 steps if sw4 is pressed
	if (buttons_checkButton(LEFT) == PUSHED) {
		IncrementSteps(7);
	}

    //Check for transition into TEST
    if (buttons_detectDoublePress(DOWN)) {
        SetState(TEST);
    }

    //Check for transition into SET_GOAL
    if (JoystickCheckLongPress() == LONG_PRESS) {
        SetState(SET_GOAL);
    }
}

//Checks if the Screen or Unit needs to be changed
void CheckScreenTransition(void) {
    if (JoystickCheckDirection(JS_RIGHT)) {
        IncrementScreen();
    }
    if (JoystickCheckDirection(JS_LEFT)) {
        DecrementScreen();
    }
    if (JoystickCheckDirection(JS_UP)) {
        ToggleUnit();
    }
}

void CheckGoalComplete(void) {
    static bool goalComplete = false;
    static uint16_t prevCompleteGoal = 0;

    //Check if Goal is increased and can be reached again
    if (prevCompleteGoal < GetGoal()) {
        goalComplete = false;
    }
    
	//Check if Goal Complete
    if (!goalComplete) {
        if (GetSteps() >= GetGoal()) {
        	prevCompleteGoal = GetGoal();
            SetState(GOAL_COMPLETE);
            goalComplete = true;
        }
    }
}
