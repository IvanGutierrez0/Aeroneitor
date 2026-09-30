#include "mpu.h"
#include <Arduino.h>

Adafruit_MPU6050 mpu;

void mpu_setup () {
  Serial.println("Inicializando MPU6050...");
  if (!mpu.begin()) {
    Serial.println("¡No se encontró el sensor MPU6050!");
    while (1) { delay(10); }
  }
  Serial.println("MPU6050 listo.");

  mpu.setAccelerometerRange(MPU6050_RANGE_2_G);
  mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);
}

char mpu_getdir() {
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);

  float manoz = atan2(a.acceleration.y, sqrt(pow(a.acceleration.x, 2) + pow(a.acceleration.z, 2))) * 180.0 / M_PI;

  float manox = atan2(a.acceleration.x, sqrt(pow(a.acceleration.y, 2) + pow(a.acceleration.z, 2))) * 180.0 / M_PI;

  char direccion = 'p';

  if (manoz < -45.0) {
    direccion = 'b';
  } 
  else if (manoz > 45.0) {
    direccion = 'f';
  } 
  else if (manox > 45.0) {
    direccion = 'r';
  } 
  else if (manox < -45.0) {
    direccion = 'l';
  }

  return direccion;
}