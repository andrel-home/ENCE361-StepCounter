#include "tasks/task_statemachine.h"

void StatemachineTaskExecute(void) {
    //Run execute functions for different machine states
    switch (GetState()) {
        case MAIN:
            MainStateExecute();
            break;

        case SET_GOAL:
            SetGoalStateExecute();
            break;

        case TEST:
        	TestStateExecute();
            break;

        case GOAL_COMPLETE:
            GoalCompleteStateExecute();
            break;

        default:
        	break;
    }

    //Light LEDs based on goal progress
    rgb_led_goal_progress(GetStepGoalPercentage());
}
