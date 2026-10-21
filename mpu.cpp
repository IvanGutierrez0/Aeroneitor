#include "mpu.h"
#include <Arduino.h>

Adafruit_MPU6050 mpu;
int angulo_lec = 30;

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

  if (manoz < -angulo_lec) {
    direccion = 'b';
  } 
  else if (manoz > angulo_lec) {
    direccion = 'f';
  } 
  else if (manox > angulo_lec) {
    direccion = 'r';
  } 
  else if (manox < -angulo_lec) {
    direccion = 'l';
  }

  return direccion;
}