#include "TelloESP32.h"

using namespace TelloControl;

const char* TELLO_SSID = "TELLO-FE5972";
const char* TELLO_PASSWORD = "";  //"0TQDG5KEUBKS96";
const int speed = 100;

TelloESP32 tello;

void err_callback(const char* command, const char* errorMessage) {
  Serial.printf("Error '%s' : %s\n", command, errorMessage);
}

TelloStatus drone_setup() {

  tello.setErrorCallback(err_callback);

  Serial.print("Conecting to Drone");
  TelloStatus status = tello.connect(TELLO_SSID, TELLO_PASSWORD);

  if (status == TelloStatus::OK) {
    Serial.println("Conecction successful\n");   
  } else {
    Serial.println("Conecction error\n");
    for(;;){;}; 
  }

  tello.set_speed(speed);

  return status;
}