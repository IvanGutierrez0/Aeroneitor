#include "mpu.h"
#include "drone.h"

void setup(void) {
  Serial.begin(115200);
  while (!Serial) delay(10);

  drone_setup();

  tello.takeoff();

  delay(10000);

  tello.land();

  //mpu_setup();
}

void loop() {

  //Serial.println(mpu_getdir());

  //delay(200);
}