#include "stepcounter.h"

//Conversion Defines
#define STEPS_TO_MM 800
#define MM_IN_KM 1000000
#define MM_TO_YARDS(value) (value / 1000 * 109361 / 100000)

static uint16_t numSteps = 0;
static uint16_t curGoal = 1000;
static uint16_t newGoal = 500;

uint16_t GetSteps(void) {
    return numSteps;
}

void IncrementSteps(int16_t steps) {
    numSteps += steps;
}

uint16_t GetGoal(void) {
    return curGoal;
}


uint16_t GetStepDistanceM() {
	return ((numSteps * STEPS_TO_MM) % MM_IN_KM) / 10000;
}

uint16_t GetStepDistanceKm() {
	return (numSteps * STEPS_TO_MM) / MM_IN_KM;
}

uint16_t GetStepDistanceYards() {
	return (MM_TO_YARDS(numSteps * STEPS_TO_MM));
}


uint8_t GetStepGoalPercentage() {
	return 100*numSteps/curGoal;
}

void SetNewGoal(uint16_t value) {
	newGoal = value;
}

void ConfirmNewGoal(void) {
	curGoal = newGoal;
}

uint16_t GetNewGoal() {
	return newGoal;
}
