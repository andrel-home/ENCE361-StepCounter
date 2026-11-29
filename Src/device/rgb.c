/*
 * rgb.c
 *
 *  Created on: Dec 5, 2024
 *      Author: fsy13
 */

#include <stdbool.h>

#include "device/rgb.h"
#include "main.h"
#include "gpio.h"
#include "pwm.h"

typedef struct
{
	void* port;
	uint16_t pin;
	bool active_high;
	bool is_pwm;
} rgb_gpio_config_t;

const rgb_gpio_config_t RGB_LEDS[RGB_NUM_LEDS] =
 {
	[RGB_LEFT] = {
			.port = GPIOF,
			.pin = GPIO_PIN_3,
			.active_high = false,
			.is_pwm = false
	},
	[RGB_DOWN] = {
			.port = GPIOC,
			.pin = GPIO_PIN_2,
			.active_high = false,
			.is_pwm = false
	},
	[RGB_UP] = {
			.port = &htim2,
			.pin = TIM_CHANNEL_3,
			.active_high = false,
			.is_pwm = true
	},
	[RGB_RIGHT] = {
			.port = GPIOC,
			.pin = GPIO_PIN_12,
			.active_high = false,
			.is_pwm = false
	}
 };

const rgb_gpio_config_t RGB_COLOURS[RGB_NUM_COLOURS] =
 {
	[RGB_RED] = {
			.port = GPIOD,
			.pin = GPIO_PIN_3,
			.active_high = true
	},
	[RGB_GREEN] = {
			.port = GPIOD,
			.pin = GPIO_PIN_2,
			.active_high = true
	},
	[RGB_BLUE] = {
			.port = GPIOD,
			.pin = GPIO_PIN_4,
			.active_high = true
	},
 };

void rgb_led_init(void)
{
	rgb_colour_all_on();

	HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_3);
	pwm_setDutyCycle(&htim2, TIM_CHANNEL_3, 0);

}


uint8_t rgb_led_pwm_get(rgb_led_t led)
{
	if (!RGB_LEDS[led].is_pwm) return 0;
	return pwm_getDutyCycle(RGB_LEDS[led].port, RGB_LEDS[led].pin);
}

void rgb_led_pwm_set(rgb_led_t led, uint8_t duty)
{
	if (!RGB_LEDS[led].is_pwm) return;
	pwm_setDutyCycle(RGB_LEDS[led].port, RGB_LEDS[led].pin, duty);
}


void rgb_led_on(rgb_led_t led)
{
	if (RGB_LEDS[led].is_pwm) return;
	GPIO_PinState state = RGB_LEDS[led].active_high ? GPIO_PIN_SET : GPIO_PIN_RESET;
	HAL_GPIO_WritePin(RGB_LEDS[led].port, RGB_LEDS[led].pin, state);
}

void rgb_colour_on(rgb_colour_t colour)
{
	GPIO_PinState state = RGB_COLOURS[colour].active_high ? GPIO_PIN_SET : GPIO_PIN_RESET;
	HAL_GPIO_WritePin(RGB_COLOURS[colour].port, RGB_COLOURS[colour].pin, state);
}

void rgb_led_off(rgb_led_t led)
{
	if (RGB_LEDS[led].is_pwm) return;
	GPIO_PinState state = RGB_LEDS[led].active_high ? GPIO_PIN_RESET : GPIO_PIN_SET;
	HAL_GPIO_WritePin(RGB_LEDS[led].port, RGB_LEDS[led].pin, state);
}

void rgb_colour_off(rgb_colour_t colour)
{
	GPIO_PinState state = RGB_COLOURS[colour].active_high ? GPIO_PIN_RESET : GPIO_PIN_SET;
	HAL_GPIO_WritePin(RGB_COLOURS[colour].port, RGB_COLOURS[colour].pin, state);
}

void rgb_led_toggle(rgb_led_t led)
{
	if (RGB_LEDS[led].is_pwm) return;
	HAL_GPIO_TogglePin(RGB_LEDS[led].port, RGB_LEDS[led].pin);
}

void rgb_colour_toggle(rgb_colour_t colour)
{
	HAL_GPIO_TogglePin(RGB_COLOURS[colour].port, RGB_COLOURS[colour].pin);
}


void rgb_led_all_on(void)
{
	for (uint8_t i = 0; i < RGB_NUM_LEDS; i++)
	{
		if (RGB_LEDS[i].is_pwm) continue;
		rgb_led_on(i);
	}
}

void rgb_led_all_off(void)
{
	for (uint8_t i = 0; i < RGB_NUM_LEDS; i++)
	{
		if (RGB_LEDS[i].is_pwm) continue;
		rgb_led_off(i);
	}
}

void rgb_colour_all_on(void)
{
	for (uint8_t i = 0; i < RGB_NUM_COLOURS; i++)
	{
		rgb_colour_on(i);
	}
}

void rgb_colour_all_off(void)
{
	for (uint8_t i = 0; i < RGB_NUM_COLOURS; i++)
	{
		rgb_colour_off(i);
	}
}

//Lights up LEDs dependant on goal progress
void rgb_led_goal_progress(uint8_t goalPercentage)
{
    if (goalPercentage >= 100) {

		//Goal complete, light up Green
        rgb_colour_all_off();
        rgb_colour_on(RGB_GREEN);
		
        rgb_led_on(RGB_RIGHT);

    } else {
        rgb_led_off(RGB_RIGHT);
        rgb_colour_all_on();
    }

    if (goalPercentage >= 75) {
        rgb_led_on(RGB_DOWN);
    } else {
        rgb_led_off(RGB_DOWN);
    }

    if (goalPercentage >= 50) {
        rgb_led_on(RGB_LEFT);
    } else {
        rgb_led_off(RGB_LEFT);
    }

    if (goalPercentage <= 25) {
        rgb_led_pwm_set(RGB_UP, goalPercentage * 4);
    }
}
