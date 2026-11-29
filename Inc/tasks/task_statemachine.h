#ifndef __TASK_STATEMACHINE_H
#define __TASK_STATEMACHINE_H

#include "statemachine.h"
#include "stepcounter.h"

#include "states/state_main.h"
#include "states/state_SetGoal.h"
#include "states/state_test.h"
#include "states/state_goalcomplete.h"

#include "device/rgb.h"

#define MACHINE_FREQUENCY_HZ 30

void StatemachineTaskExecute(void);

#endif
