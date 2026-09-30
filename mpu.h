#ifndef MPU_H
#define MPU_H

#include <Adafruit_MPU6050.h>

extern Adafruit_MPU6050 mpu; 

void mpu_setup();
char mpu_getdir();

#endif
