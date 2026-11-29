#ifndef __TASK_ACCELEROMETER_H
#define __TASK_ACCELEROMETER_H

#include "imu_lsm6ds.h"

void AccelInit(void);

//Adds to Step count on Interupt
void ImuTakeStep();

#endif
