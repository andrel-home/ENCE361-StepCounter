#ifndef __APP_H__
#define __APP_H__

#include "device/accelerometer.h"
#include "tasks/task_oled.h"
#include "gpio.h"
#include "device/rgb.h"
#include "tasks/buttons.h"
#include "adc.h"
#include "stepcounter.h"

// Task Scheduler Includes
#include "tasks/task_statemachine.h"
#include "tasks/buttons.h"
#include "tasks/task_joystick.h"

#define TICK_FREQUENCY_HZ 1000
#define HZ_TO_TICKS(FREQUENCY_HZ) (TICK_FREQUENCY_HZ/FREQUENCY_HZ)

#define MACHINE_PERIOD_TICKS (TICK_FREQUENCY_HZ/MACHINE_FREQUENCY_HZ)
#define BUTTON_PERIOD_TICKS (TICK_FREQUENCY_HZ/BUTTON_FREQUENCY_HZ)
#define JOYSTICK_PERIOD_TICKS (TICK_FREQUENCY_HZ/JOYSTICK_FREQUENCY_HZ)
#define OLED_PERIOD_TICKS (TICK_FREQUENCY_HZ/OLED_FREQUENCY_HZ)



void AppInit(void);
void AppMain(void);

#endif /*__APP_H__ */
