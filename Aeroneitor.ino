#include "mpu.h"
#include "drone.h"

// Tasa de baudios de la interfaz serie
#define BAUD_RATE 115200

// Direcciones para el dron
#define PARADA      'p'
#define ADELANTE    'f'
#define ATRAS       'b'
#define IZQUIERDA   'l'
#define DERECHA     'r'

// Pines de conexión del joystick
#define TAKEOFF 5
#define YAW     35
#define THROTLE 34

// Velocidad de movimiento del dron
#define VELOCIDAD   50

// Valores de calibración para el jostick
#define MIN_POINT   0         // Valor mínimo del joystick
#define MID_POINT   2048      // Punto medio de mapeo joystick
#define MAX_POINT   4095      // Valor máximo del joystick
#define DEAD_ZONE   1024      // Zona muerta del joystick

// Intervalo mínimo entre interrupciones
#define INTERVALO_MIN_INT   1000

// Array de direcciones (se inicializa al estado parada)
char direcciones[2] = {PARADA, PARADA};

// Indica si el dron esta en vuelo
bool isFlying = false;

// Indica si se ha producido una interrupción
volatile bool takeoffInt = false;

// Tiempo desde la última interrupción (para el antirrebote)
volatile unsigned long takeoffAnterior = 0;

/**
 * @brief Rutina de servicio de interrupción para el botón de despegue y aterrizaje
 */
void IRAM_ATTR isrTakeoff() {
  unsigned long ahora = millis();
  
  if ( ( ahora - takeoffAnterior ) > INTERVALO_MIN_INT ) {
    takeoffInt = true;
    takeoffAnterior = ahora;
  }
}

void setup(void) {
  // Inicialización de la interfaz serie
  Serial.begin( BAUD_RATE );
  while ( !Serial );

  // Inicialización de la conexión con el dron
  drone_setup();

  // Inicialización de la conexión con la MPU
  mpu_setup();

  // Configuración del pin de interrupción para el despegue y aterrizaje
  pinMode( TAKEOFF, INPUT_PULLUP );
  attachInterrupt( digitalPinToInterrupt( TAKEOFF ), isrTakeoff, FALLING );

  // Retardo y mensaje de confirmación
  delay( 1000 );
  Serial.println( "Drone ready" );
}

void loop() {
  // Comprobar si ha ocurrido una interrupción de aterrizaje o despegue
  if ( takeoffInt ) {
    takeoffInt = false;
    
    if ( !isFlying ) {
      tello.takeoff();
      isFlying = true;
    } else {
      tello.land();
      isFlying = false;
    }
  }

  // Leer los valores del joystick
  int xPosition = analogRead( YAW );
  int yPosition = analogRead( THROTLE );

  // Variables para la velocidad vertical y de yaw
  int vel_ud = 0;
  int vel_yaw = 0;

  // Cálculo de la velocidad vertical y de yaw en función de la posición del joystick
  //vel_ud = VELOCIDAD * map( yPosition, MIN_POINT, MAX_POINT, -1, 1 );
  //vel_yaw = VELOCIDAD * map( xPosition, MIN_POINT, MAX_POINT, -1, 1 );
  if (yPosition > MID_POINT + DEAD_ZONE || yPosition < MID_POINT - DEAD_ZONE) {
    vel_ud = map(yPosition, MIN_POINT, MAX_POINT, -VELOCIDAD, VELOCIDAD);
  }

  if (xPosition > MID_POINT + DEAD_ZONE || xPosition < MID_POINT - DEAD_ZONE) {
    vel_yaw = map(xPosition, MIN_POINT, MAX_POINT, -VELOCIDAD, VELOCIDAD);
  }

  // Leer los valores de la MPU
  mpu_getdir( direcciones );

  // Determina la dirección de movimiento adelante|atrás 
  int vel_fb = 0;
  if ( direcciones[0] == ATRAS ) {
    vel_fb = -VELOCIDAD;
  } else if ( direcciones[0] == ADELANTE ) {
    vel_fb = VELOCIDAD;
  }

  // Determina la dirección de movimiento izquierda|derecha
  int vel_lr = 0;
  if ( direcciones[1] == IZQUIERDA ) {
    vel_lr = -VELOCIDAD;
  } else if ( direcciones[1] == DERECHA ) {
    vel_lr = VELOCIDAD;
  }

  // Enviar comandos de control solo si está volando
  if ( isFlying ) {
    tello.send_rc_control( vel_lr, vel_fb, vel_ud, vel_yaw );
  }

  // Log de los comandos enviados
  Serial.printf("%c, %c | ud: %d \n", direcciones[0], direcciones[1], vel_ud);

  // Retardo para no saturar la conexión
  delay(25);
}