#include "BluetoothSerial.h"

BluetoothSerial SerialBT;

// REQUISITO: Cambia este nombre por el nombre Bluetooth exacto de tu módulo BK3432
// Nombres comunes de fábrica: "BK3432", "MindWave", "TGAM_BT", "HC-05"
String dispositivoTarget = "XINWEILAI"; 

// Variables para el parseo del protocolo ThinkGear (NeuroSky)
byte payloadData[64];
byte poorQuality = 200;
byte attention = 0;
byte meditation = 0;

void setup() {
  Serial.begin(115200);
  
  // Inicia el Bluetooth del ESP32 en modo Maestro (Master)
  SerialBT.begin("ESP32_EEG_Reader", true); 
  Serial.println("Buscando y conectando al módulo BK3432...");

  // Intenta la conexión por nombre
  bool conectado = SerialBT.connect(dispositivoTarget);
  
  if (conectado) {
    Serial.println("¡Conectado exitosamente al BK3432!");
  } else {
    Serial.println("Error: No se pudo conectar. Reiniciando búsqueda...");
    while(!SerialBT.connect(dispositivoTarget)) {
      delay(2000);
      Serial.print(".");
    }
    Serial.println("\n¡Conectado!");
  }
}

void loop() {
  // Si hay datos fluyendo desde el BK3432
  if (SerialBT.available()) {
    // Buscamos el encabezado de sincronización del protocolo ThinkGear (0xAA 0xAA)
    if (SerialBT.read() == 0xAA) {
      if (SerialBT.read() == 0xAA) {
        
        byte payloadLength = SerialBT.read();
        if (payloadLength > 169) return; // Error de longitud (fuera de rango)
        
        for (int i = 0; i < payloadLength; i++) {
          while(!SerialBT.available()); // Espera a que llegue el byte
          payloadData[i] = SerialBT.read();
        }

        parseThinkGear(payloadLength);

      }
    }
  }
}

// Función para desglosar los bytes según el protocolo oficial de NeuroSky
void parseThinkGear(byte length) {
  for (int i = 0; i < length; i++) {
    switch (payloadData[i]) {
      case 0x02: // Byte de calidad de señal (0 = Excelente, 200 = Sin contacto)
        poorQuality = payloadData[++i];
        break;
      case 0x04: // Byte de Atención (0 a 100)
        attention = payloadData[++i];
        break;
      case 0x05: // Byte de Meditación (0 a 100)
        meditation = payloadData[++i];
        break;
      case 0x80: // Onda RAW (Onda cerebral en bruto, ocupa 2 bytes)
        i += 3; // Saltamos el sub-length y los 2 bytes de datos raw para agilizar el bucle
        break;
      case 0x83: // Ritmos ASIC (Alpha, Beta, Theta, Gamma)
        i += 25; // Saltamos los 24 bytes de las bandas de frecuencia procesadas
        break;
      default:
        break;
    }
  }

  // Imprime los resultados en el Monitor Serie del PC
  Serial.print("Calidad: "); Serial.print(poorQuality);
  Serial.print(" | Atención: "); Serial.print(attention);
  Serial.print(" | Meditación: "); Serial.println(meditation);
}
