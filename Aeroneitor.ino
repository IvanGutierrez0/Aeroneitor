#include "mpu.h"
#include "drone.h"

#define BUTTON 5

bool isFlying = false;
volatile bool interrupt = false;
int velocidad = 50;

void setup(void) {
  Serial.begin(115200);
  while (!Serial) delay(10);

  drone_setup();

  mpu_setup();

  pinMode(BUTTON, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(BUTTON), xinterrupt, FALLING);

  delay(3000);
  Serial.println("Drone ready");
}

void loop() {

  if(interrupt){
    if(isFlying == false){
      tello.takeoff();
      isFlying = true;
      interrupt = false;
    }else{
      tello.land();
      isFlying = false;
      interrupt = false;
    }
  }

  switch(mpu_getdir()){
    case 'b':
      tello.send_rc_control(0, -velocidad, 0, 0);
      //tello.move_back(30);
    break;
    case 'f':
      tello.send_rc_control(0, velocidad, 0, 0);
      //tello.move_forward(30);
    break;
    case 'r':
      tello.send_rc_control(velocidad, 0, 0, 0);
      //tello.move_right(30);
    break;
    case 'l':
      tello.send_rc_control(-velocidad, 0, 0, 0);
      //tello.move_left(30);
    break;
    case 'p':
    break;
  };

  Serial.println(mpu_getdir());

  delay(25);
}

void xinterrupt() {
  interrupt = true;
}