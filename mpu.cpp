/**
* Título:             mpu.c
* Plataforma:         ESP32 Wrover Module 
* Desarrollado por:   Alejandro Jordán Durán, Javier Garrido García e Iván Gutiérrez García
* 
* Fecha: 07/10/2026
*/

#include "mpu.h"
#include <Arduino.h>

//Ángulo mínimo a partir del que se registra una dirección
const float ANGULO_DIR = 30;

//Objeto para gestionar la MPU
Adafruit_MPU6050 mpu;

void mpu_setup() {
  //Establecer la conexión con la MPU
  if ( !mpu.begin() ) while ( true );

  //Ajustar los parámetros para el funcionamiento
  mpu.setAccelerometerRange( MPU6050_RANGE_2_G );
  mpu.setFilterBandwidth( MPU6050_BAND_21_HZ );
}

void mpu_getdir( char* direcciones ) {
  //Variables para la lectura de la MPU
  sensors_event_t a, g, temp;

  //Lectura de la MPU
  mpu.getEvent( &a, &g, &temp );

  //Cálculo del ángulo de inclinación
  float manoZ = atan2(a.acceleration.y, sqrt(pow(a.acceleration.x, 2) + pow(a.acceleration.z, 2))) * 180.0 / M_PI;
  float manoX = atan2(a.acceleration.x, sqrt(pow(a.acceleration.y, 2) + pow(a.acceleration.z, 2))) * 180.0 / M_PI;

  //En caso de no tener la inclinación suficiente se devuelve p
  direcciones[0] = 'p';
  direcciones[1] = 'p';

  //Elección de la dirección en función del ángulo
  if ( manoZ < -ANGULO_DIR ) {
    direcciones[0] = 'b';
  } 
  else if ( manoZ > ANGULO_DIR ) {
    direcciones[0] = 'f';
  } 
  
  if ( manoX > ANGULO_DIR ) {
    direcciones[1] = 'r';
  } 
  else if ( manoX < -ANGULO_DIR ) {
    direcciones[1] = 'l';
  }
}