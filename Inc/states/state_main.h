#ifndef __STATE_MAIN_H
#define __STATE_MAIN_H

#include "tasks/buttons.h"
#include "tasks/task_joystick.h"
#include "statemachine.h"
#include "device/screen_ui.h"
#include "tim.h"
#include "pwm.h"

#include "stepcounter.h"

void MainStateExecute(void);

#endif