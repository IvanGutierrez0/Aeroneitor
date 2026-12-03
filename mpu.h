/**
* Título:             mpu.h
* Plataforma:         ESP32 Wrover Module, MPU5060
* Desarrollado por:   Alejandro Jordán Durán, Javier Garrido García e Iván Gutiérrez García
*
* Fecha: 07/10/2026
*
* Funcionalidad: Biblioteca para la gestión de la MPU
*/

#ifndef MPU_H
#define MPU_H

#include <Adafruit_MPU6050.h>

//Objeto para gestionar la MPU
extern Adafruit_MPU6050 mpu; 

/**
 * @brief Inicia la conexión serie y configura los parámetros para el funcionamiento
 */
void mpu_setup();

/**
 * @brief Direcciones a laa que apunta la MPU
 * @param direcciones Puntero a un vector donde direcciones[0] = f|b|p y direcciones[1] = l|r|p
 */
void mpu_getdir( char* direcciones );

#endif
