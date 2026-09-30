#include "mpu.h"

void setup(void) {
  Serial.begin(115200);
  while (!Serial) delay(10);

  mpu_setup();
}

void loop() {

  Serial.println(mpu_getdir());

  delay(200);
}