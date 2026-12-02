# BCI TGAM para Esp32
---
Este programa implementa tanto la **conexión Bluetooth** con el módulo TGAM como la
**lectura y análisis** de las tramas enviadas por este.

## Plataforma:
---
Este programa se ha desarrollado para un **Esp32 Wrover Module** y realiza la conexión
con el módulo **Bluetooth Classic HC-05** que va soldado al **TGAM v1.0 Thinkgear**
que realiza las lecturas de los valores para formar el EEG.

## Funcionamiento (Esquema general):
---
El módulo TGAM lee las diferencias de potencial en la cabeza del usuario y prepara
una trama con estos datos. Esta, se envía por una conexión serie mediante UART al
módulo Bluetooth HC-05.

El módulo es el encargado de establecer un enlace Bluetooth con el Esp32, que actúa
como maestro. Una vez preparado, comienza a enviar las tramas que recibe del módulo
TGAM.

El Esp32 es el encargado de recibir las tramas de forma sícrona y de procesarlas,
analizando los datos que contienen.

Cabe destacar que este programa solamente lee la trama recibida, elimina todos los
caracteres de control y formatea la salida por secciones dadas como `código: datos`. 
A continuación se muestran los distintintos tipos de secciones.

## Bytecodes:
---
Aquí esta la información necesaria para poder usar los datos proporcionados por el
programa. Nótese que hay dos tipos tipos de códigos según la longitud en bytes de
la sección de datos.

Además, no siempre aparecerán todos los códigos en cada trama. Por ejemplo, los
códigos **0x04** y **0x05** solo se envían una vez cada segundo y frente a niveles
de ruido altos se omitirán. Para más información se puede consultar el manual. 

### Códigos monobyte:
| Extended Code Level | [CODE] | (Byte) [LENGTH] | Data Value Meaning |
| --- | --- | --- | --- |
| 0 | `0x02` | - | POOR_SIGNAL Quality (0-255) |
| 0 | `0x03` | - | HEART_RATE (0-255) Once/s on EGO. |
| 0 | `0x04` | - | ATTENTION eSense (0 to 100) |
| 0 | `0x05` | - | MEDITATION eSense (0 to 100) |
| 0 | `0x06` | - | 8BIT_RAW Wave Value (0-255) |
| 0 | `0x07` | - | RAW_MARKER Section Start (0) |

### Códigos multibyte:
| Extended Code Level | [CODE] | (Byte) [LENGTH] | Data Value Meaning |
| :--- | :--- | :--- | :--- |
| 0 | 0x80 | 2 | RAW Wave Value: a single big-endian 16-bit two's-complement signed value (high-order byte followed by low-order byte) (-32768 to 32767) |
| 0 | 0x81 | 32 | EEG_POWER: eight big-endian 4-byte IEEE 754 floating point values representing delta, theta, low-alpha high-alpha, low-beta, high-beta, low-gamma, and mid-gamma EEG band power values |
| 0 | 0x83 | 24 | ASIC_EEG_POWER: eight big-endian 3-byte unsigned integer values representing delta, theta, low-alpha high-alpha, low-beta, high-beta, low-gamma, and mid-gamma EEG band power values |
| 0 | 0x86 | 2 | RRINTERVAL: two byte big-endian unsigned integer representing the milliseconds between two R-peaks |
| Any | 0x55 | - | NEVER USED (reserved for [EXCODE]) |
| Any | 0xAA | - | NEVER USED (reserved for [SYNC]) |