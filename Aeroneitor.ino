#include "mpu.h"
#include "drone.h"

#define Takeoff 5
#define YAW 35
#define THROTLE 34

bool isFlying = false;
volatile bool takeoffint = false;

int velocidad = 50;     // velocidad para inclinación (MPU)
int velocidad_ud = 50;  // velocidad para subir/bajar
int dead_zone = 1500;    // zona muerta joystick
int mid_range = 2048;   // zona media de mapeo joystick

// Se deja espacio para el terminador y un valor por defecto ('p' = parado)
char direcciones[3] = {'p', 'p', '\0'};

// Antirrebote del botón de despegue/aterrizaje (ms)
const unsigned long intervalo = 2000;
volatile unsigned long takeoffanterior = 0;

// Solo el botón de despegue usa interrupción
void IRAM_ATTR takeoffxint() {
  unsigned long ahora = millis();
  if ((ahora - takeoffanterior) > intervalo) {
    takeoffint = true;
    takeoffanterior = ahora;
  }
}

void setup(void) {
  Serial.begin(115200);
  while (!Serial) delay(10);

  drone_setup();
  mpu_setup();

  pinMode(Takeoff, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(Takeoff), takeoffxint, FALLING);

  delay(3000);
  Serial.println("Drone ready");
}

void loop() {
  // --- Despegar / aterrizar ---
  if (takeoffint) {
    takeoffint = false;
    if (!isFlying) {
      Serial.println("Despegando");
      tello.takeoff();
      isFlying = true;
    } else {
      Serial.println("Aterrizando");
      tello.land();
      isFlying = false;
    }
  }

  int xPosition = analogRead(YAW);
  int yPosition = analogRead(THROTLE);

  int ThrotleP = 0;
  int YawP = 0;

  if (xPosition > mid_range + dead_zone || xPosition < mid_range - dead_zone) {
    YawP = map(xPosition, 0, 4095, -velocidad, velocidad);
  }

  if (yPosition > mid_range + dead_zone || yPosition < mid_range - dead_zone) {
    ThrotleP = map(yPosition, 0, 4095, -velocidad, velocidad);
  }

  int vel_ud = ThrotleP;
  int vel_ya = YawP;

  // --- Adelante/atrás e izquierda/derecha según el MPU ---
  mpu_getdir(direcciones);

  int vel_fb = 0;  // adelante/atrás
  if (direcciones[0] == 'b') {
    vel_fb = -velocidad;
  } else if (direcciones[0] == 'f') {
    vel_fb = velocidad;
  }

  int vel_lr = 0;  // izquierda/derecha
  if (direcciones[1] == 'l') {
    vel_lr = -velocidad;
  } else if (direcciones[1] == 'r') {
    vel_lr = velocidad;
  }

  // --- Enviar control solo si está volando ---
  if (isFlying) {
    tello.send_rc_control(vel_lr, vel_fb, vel_ud, vel_ya);
  }

  Serial.print(direcciones[0]);
  Serial.print(", ");
  Serial.print(direcciones[1]);
  Serial.print(" | ud: ");
  Serial.println(vel_ud);

  delay(25);
}
