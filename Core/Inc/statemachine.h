#ifndef __STATEMACHINE_H
#define __STATEMACHINE_H

typedef enum {
	MAIN = 0,
	SET_GOAL,
	TEST,
	GOAL_COMPLETE,
	NUM_COUNTER_STATES
} counter_states_t;

typedef enum {
	STEPS,
	GOAL_PROGRESS,
	DISTANCE,
	NUM_COUNTER_SCREENS
} counter_screens_t;

typedef enum {
	UNIT_A,
	UNIT_B,
	NUM_COUNTER_UNITS
} counter_units_t;

//State Functions
counter_states_t GetState(void);
void SetState(counter_states_t state);

//Screen Functions
counter_screens_t GetScreen(void);
void SetScreen(counter_screens_t screen);
void IncrementScreen(void);
void DecrementScreen(void);

//Unit functions
counter_units_t GetUnit(void);
void ToggleUnit(void);

#endif