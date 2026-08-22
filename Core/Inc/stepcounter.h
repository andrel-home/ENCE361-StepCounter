#ifndef __STEPCOUNTER_H
#define __STEPCOUNTER_H

#include <stdint.h>

//Step Goal Defines
#define GOAL_MAX 15000
#define GOAL_MIN 500
#define GOAL_RANGE (GOAL_MAX - GOAL_MIN)

//Step funcs
uint16_t GetSteps();
void IncrementSteps(int16_t steps);

//Goal funcs
uint16_t GetGoal();
void SetNewGoal(uint16_t value);
void ConfirmNewGoal();

//Getter funcs
uint16_t GetStepDistanceM();
uint16_t GetStepDistanceKm();
uint16_t GetStepDistanceYards();
uint8_t GetStepGoalPercentage();
uint16_t GetNewGoal();


#endif
