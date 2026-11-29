#ifndef __TASK_JOYSTICK_H
#define __TASK_JOYSTICK_H

#include <stdbool.h>

#define JOYSTICK_FREQUENCY_HZ 30

typedef enum {
	NO_PRESS,
	SHORT_PRESS,
	LONG_PRESS
} joystick_press_t;

typedef enum {
	JS_LEFT,
	JS_RIGHT,
	JS_UP,
	JS_DOWN
} joystick_direction_t;

void JoystickTaskExecute(void);

//Detects how long the JS button is held down for,
//Returning Long press if over the defined time,
//Or Short press if not
joystick_press_t JoystickCheckLongPress(void);

//Checks if the joystick is over a defined percentage displacement in a direction.
//Only returns true once, and then will not again until moved below threshold
bool JoystickCheckDirection(joystick_direction_t direction);
bool JoystickOverThreshold(joystick_direction_t direction);

#endif /*__TASK_JOYSTICK_H */
