#include "statemachine.h"

static counter_states_t curState = MAIN;
static counter_screens_t curScreen = STEPS;
static counter_units_t curUnit = UNIT_A;

//--- State Functions ----------------------------------------------------------------------
counter_states_t GetState(void) {
    return curState;
}

void SetState(counter_states_t state) {
    curState = state;
}

//--- Screen Functions ---------------------------------------------------------------------
counter_screens_t GetScreen(void) {
    return curScreen;
}

void SetScreen(counter_screens_t screen) {
    curScreen = screen;
}

void IncrementScreen(void) {
    curScreen = (curScreen + 1) % NUM_COUNTER_SCREENS;
}

void DecrementScreen(void) {
    curScreen = (curScreen + (NUM_COUNTER_SCREENS - 1)) % NUM_COUNTER_SCREENS;
}

//--- Unit Functions -----------------------------------------------------------------------
counter_units_t GetUnit(void) {
    return curUnit;
}

void ToggleUnit(void) {
    curUnit = (curUnit + 1) % NUM_COUNTER_UNITS;
}