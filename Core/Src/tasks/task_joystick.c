#include "tasks/task_joystick.h"
#include "device/user_adc.h"

#include "statemachine.h"
#include "tasks/buttons.h"
#include "gpio.h"

//Percentage threshold for displacement of the JS
#define JOYSTICK_INPUT_THRESHOLD 80

#define LONG_CLICK_DURATION 1
#define LONG_CLICK_DURATION_TICKS (LONG_CLICK_DURATION * 1000)

void JoystickTaskExecute(void)
{
	StartADC();
}

joystick_press_t JoystickCheckLongPress(void)
{
	static bool pressed = false;
	static uint32_t longPressTickThreshold = 0;
	buttonState_t joystickState = buttons_checkButton(JOYSTICK);

	if (joystickState == PUSHED) { //JS Pressed, start timer
		pressed = true;
		longPressTickThreshold = HAL_GetTick() + LONG_CLICK_DURATION_TICKS;
		
	} else if (joystickState == RELEASED) {
		pressed = false;
	}
		
	if (pressed) { //JS Pressed
		if (HAL_GetTick() >= longPressTickThreshold ){ //Over timer threshold
			pressed = false;
			return LONG_PRESS;
		}

	} else { //JS Released or Not pressed
		if (HAL_GetTick() < longPressTickThreshold) { //Under timer threshold
			longPressTickThreshold = 0;
			return SHORT_PRESS;
		}
	}
	return NO_PRESS;
}

bool JoystickCheckDirection(joystick_direction_t direction) {
	static bool over_js_threshold[4] = {false,false,false,false};

	//Over threshold
	if (JoystickOverThreshold(direction) && !over_js_threshold[direction]) {
		over_js_threshold[direction] = true;
		return true;
	}

	//Not over threshold
	if (!JoystickOverThreshold(direction)) {
		over_js_threshold[direction] = false;
	}
	return false;
}

bool JoystickOverThreshold(joystick_direction_t direction) {
	//Checks if JS position is over threshold in particular direction
	switch (direction) {
		case (JS_LEFT):
			if (GetJoystickX() >= JOYSTICK_INPUT_THRESHOLD) {
				return true;
			}
			break;

		case (JS_RIGHT):
			if (GetJoystickX() <=  -JOYSTICK_INPUT_THRESHOLD) {
				return true;
			}
			break;

		case (JS_UP):
			if (GetJoystickY() <= -JOYSTICK_INPUT_THRESHOLD) {
				return true;
			}
			break;

		case (JS_DOWN):
			if (GetJoystickY() >= JOYSTICK_INPUT_THRESHOLD) {}
			//Unused
			break;

		default:
			break;
	}
	return false;
}

