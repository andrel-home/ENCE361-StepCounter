#ifndef __STATE_SetGoal_H
#define __STATE_SetGoal_H

#include <stdbool.h>
#include "stepcounter.h"
#include "statemachine.h"
#include "device/user_adc.h"
#include "tasks/buttons.h"
#include "tasks/task_joystick.h"

void SetGoalStateExecute(void);

//Allows setting of Step Goal via Potentiometer
void SetGoalValue(void);

#endif
