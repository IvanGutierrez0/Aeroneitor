# Aeroneitor

## Team Components:
  - Iván Gutiérrez García
  - Francisco Javier Garrido García
  - Alejandro Jordán Durán

Electronic Components:
  - Brain: Freenove ESP32 WROVER
  - Accelerometer: MPU6050
  - Dron: Tello (https://dl-cdn.ryzerobotics.com/downloads/Tello/201806mul/Tello%20User%20Manual%20V1.0_ES.pdf)

Dron Ligth Meaning:
  - Estado Normales:
    - Alterna entre rojo, verde y amarillo, patrón: Parpadea. Encendiendo y realizando pruebas de autodiagnóstico
    - Verde, patrón: Parpadea dos veces de forma periódica. Sistema de posicionamiento visual activado
    - Amarillo, patrón: Parpadea lentamente. Sistema de posicionamiento visual no disponible, la aeronave se encuentra en modo Atti (Attitude mode)
  - Estados de Carga:
    - Azul, patrón: Luz fija. La carga ha finalzado
    - Azul, patrón: Parpadea lentamente. Cargando
    - Azul, patrón: Parpadea rápidamente. Error de carga
  - Estados de advertencia:
    - Amarillo, patrón: Parpadea rápidamente. Pérdida de señal del control remoto
    - Rojo, patrón: Parpadea lentamente. Advertencia de nivel
    - Rojo, patrón: Parpadea rápidamente. Batería baja crítica
    - Rojo, patrón: Luz fija. Error crítico
