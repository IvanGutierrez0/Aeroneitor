#include "mpu.h"
#include "drone.h"

#define Takeoff 5
#define Subir 27
#define Bajar 14

bool isFlying = false;
volatile bool takeoffint = false;
volatile bool subirint = false;
volatile bool bajarint = false;
int velocidad = 50;

void setup(void) {
  Serial.begin(115200);
  while (!Serial) delay(10);

  drone_setup();

  mpu_setup();

  pinMode(Takeoff, INPUT_PULLUP);
  pinMode(Subir, INPUT_PULLUP);
  pinMode(Bajar, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(Takeoff), xinterrupt, FALLING);
  attachInterrupt(digitalPinToInterrupt(Subir), xinterrupt, FALLING);
  attachInterrupt(digitalPinToInterrupt(Bajar), xinterrupt, FALLING);

  delay(3000);
  Serial.println("Drone ready");
}

void loop() {

  if(takeoffint){
    if(isFlying == false){
      tello.takeoff();
      isFlying = true;
      takeoffint = false;
    }else{
      tello.land();
      isFlying = false;
      takeoffint = false;
    }
  }

  if(subirint){
    tello.send_rc_control(0, 0, velocidad, 0);
  }

  if(bajarint){
    tello.send_rc_control(0, 0, -velocidad, 0);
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

void takeoffxint() {
  takeoffint = true;
}

void subirxint() {
  subirint = true;
}

void bajarxint() {
  bajarint = true;
}
