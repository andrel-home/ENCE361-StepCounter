#include "tasks/task_oled.h"
#include "statemachine.h"
#include "device/screen_ui.h"


void OledTaskInit(void)
{
	ScreenInit();
}

//Prints to Oled screen based on current screen state
//Used by state MAIN, and TEST
void OledDisplayTask (void)
{
	switch (GetScreen()) {
		case STEPS:
			PrintCurrentSteps();
			break;

		case GOAL_PROGRESS:
			PrintGoalProgress();
			break;

		case DISTANCE:
			PrintCurrentDist();
			break;

		default:
			break;
	}
}

//Prints to Oled screen based on current Machine state
void OledTaskExecute(void)
{
	switch (GetState()) {
		case MAIN:
			OledDisplayTask();
			break;

		case SET_GOAL:
			PrintSetGoal();
			break;

		case TEST:
			OledDisplayTask();
			break;

		case GOAL_COMPLETE:
			DisplayGoalComplete();
			break;

		default:
			break;
	}


}
