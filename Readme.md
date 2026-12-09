# Aeroneitor

Sistema de control para dron **DJI Tello** basado en **ESP32 WROVER**, combinando lectura de inclinación mediante un acelerómetro **MPU6050** (movimiento adelante/atrás e izquierda/derecha) y un **joystick con botón** (despegue/aterrizaje, altitud y guiñada/*yaw*)[cite: 1, 3, 4, 6].

---

## Equipo de desarrollo

- **Alejandro Jordán Durán**
- **Francisco Javier Garrido García**
- **Iván Gutiérrez García**

---

## Hardware utilizado

- **Microcontrolador:** Freenove ESP32 WROVER
- **Sensor inercial / Acelerómetro:** MPU6050
- **Dron:** Tello ([Manual de usuario en español](https://dl-cdn.ryzerobotics.com/downloads/Tello/201806mul/Tello%20User%20Manual%20V1.0_ES.pdf))
- **Control manual:** Joystick analógico con pulsador

### Asignación de pines (ESP32)

| Señal / Función | Pin | Modo / Tipo | Descripción en el código |
| :--- | :---: | :--- | :--- |
| `TAKEOFF` | `5` | `INPUT_PULLUP` (interrupción `FALLING`) | Alterna entre `takeoff()` y `land()` con antirrebote (`1000 ms`) |
| `YAW` | `35` | Entrada analógica (`analogRead`) | Controla la velocidad de rotación/guiñada (`vel_yaw`) |
| `THROTLE` | `34` | Entrada analógica (`analogRead`) | Controla la velocidad vertical (`vel_ud`) |
| MPU6050 | — | Gestionada en `mpu.h` / `mpu.cpp` | Detecta inclinaciones a partir de `30°` (`f`, `b`, `l`, `r`, `p`) |

---

## Dependencias de software

### Bibliotecas externas

- **TelloESP32:** [https://github.com/sagar-koirala/TelloESP32](https://github.com/sagar-koirala/TelloESP32) — Gestión de conexión y comandos del dron Tello.
- **Adafruit MPU6050:** [https://github.com/adafruit/Adafruit_MPU6050](https://github.com/adafruit/Adafruit_MPU6050) — Lectura y configuración del sensor MPU6050 (incluye `Arduino.h` en `mpu.cpp`).

### Módulos internos del proyecto

- `drone.h`: Configura la conexión Wi-Fi al SSID del dron (`TELLO-FE5972`), el *callback* de errores y la función `drone_setup()`.
- `mpu.h` y `mpu.cpp`: Inicializan el sensor (`mpu_setup()`, rango de `2G` y ancho de banda de `21 Hz`) y calculan las direcciones (`mpu_getdir()`).
- Sketch principal: Coordina el puerto serie (`115200` baudios), el botón de despegue/aterrizaje, la lectura del joystick (calibración `0`–`4095`, punto medio `2048`, zona muerta `1600`, velocidad `50`) y el envío de `send_rc_control()` cuando está en vuelo.

---

## Significado de las luces del dron Tello

### Estados normales
- **Alterna entre rojo, verde y amarillo (parpadea):** Encendiendo y realizando pruebas de autodiagnóstico.
- **Verde (parpadea dos veces periódicamente):** Sistema de posicionamiento visual activado.
- **Amarillo (parpadea lentamente):** Sistema de posicionamiento visual no disponible; la aeronave está en modo *Atti* (*Attitude mode*).

### Estados de carga
- **Azul (luz fija):** La carga ha finalizado.
- **Azul (parpadea lentamente):** Cargando.
- **Azul (parpadea rápidamente):** Error de carga.

### Estados de advertencia
- **Amarillo (parpadea rápidamente):** Pérdida de señal del control remoto.
- **Rojo (parpadea lentamente):** Advertencia de nivel.
- **Rojo (parpadea rápidamente):** Batería baja crítica.
- **Rojo (luz fija):** Error crítico.
