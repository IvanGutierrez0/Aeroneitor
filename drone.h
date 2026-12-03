/**
* Título:             drone.h
* Plataforma:         ESP32 Wrover Module, Tello Drone
* Desarrollado por:   Alejandro Jordán Durán, Javier Garrido García e Iván Gutiérrez García
*
* Fecha: 07/10/2026
*
* Funcionalidad: Biblioteca para la gestión de la conexión con el dron
*/

#include "TelloESP32.h"

using namespace TelloControl;

//SSID y contraseña de la interfaz del dron
const char* TELLO_SSID = "TELLO-FE5972";
const char* TELLO_PASSWORD = "";

//Objeto para gestionar la conexión del dron
TelloESP32 tello;

/**
 * @brief Función de callback cuando sucede un error
 */
void err_callback(const char* command, const char* errorMessage) {
  //Serial.printf("Error '%s' : %s\n", command, errorMessage);
  return;
}

/**
 * @brief Inicializa la conexión con el dron
 * @return El estado actual de la conexión
 */
TelloStatus drone_setup() {
  //Define la función de callback en caso de error
  tello.setErrorCallback(err_callback);

  Serial.println("Conectando con el dron\n");

  //Conexión a la interfaz del dron
  TelloStatus status = tello.connect(TELLO_SSID, TELLO_PASSWORD);

  //Comprobar si el dron se ha conectado
  if ( status == TelloStatus::OK ) {
    Serial.println("Dron conectado\n");   
  } else {
    Serial.println("Fallo de conexión\n");
    while ( true ); 
  }

  return status;
}