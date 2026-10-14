#include "mpu.h"
#include "drone.h"

int i = 10;

void setup(void) {
  Serial.begin(115200);
  while (!Serial) delay(10);

  drone_setup();

  Serial.println("Despegue");
  tello.takeoff();
  delay(5000);

  mpu_setup();
}

void loop() {

  if(i > 0){
    /*switch(mpu_getdir()){
      case 'b':
        tello.move_backward(5);
      break;
      case 'f':
        tello.move_forward(5);
      break;
      case 'r':
        tello.move_right(5);
      break;
      case 'l':
        tello.move_left(5);
      break;
      case 'p':
      break;
    };*/
    tello.move_forward(5);
  }else{
    tello.land();
  }

  Serial.println(mpu_getdir());

  delay(3000);
  i--;
}