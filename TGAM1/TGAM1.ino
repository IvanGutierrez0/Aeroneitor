// Pines específicos y seguros para la placa Freenove ESP32 WROVER
#define RXD2 13  // Conectado al TXD del módulo TGAM1
#define TXD2 12  // Conectado al RXD del módulo TGAM1 (Opcional)

int payloadLength = 0;
int payloadData[170]; // Array corregido para almacenar la carga de datos
int checksum = 0;
int generatedChecksum = 0;

void setup() {
  Serial.begin(115200); // Monitor Serie de la computadora (vía cable USB de la placa)
  while (!Serial) delay(10);
  
  // Reasignación de pines para evitar conflictos con la PSRAM y la Cámara
  // Configura a 9600 si tu módulo opera en esa velocidad nativa
  Serial2.begin(9600, SERIAL_8N1, RXD2, TXD2);
  while (!Serial2) delay(10);
  
  Serial.println("Freenove ESP32 WROVER: Iniciando comunicación con TGAM1...");
}

void loop() {
  if (Serial2.available()) {
    if (Serial2.read() == 0xAAAA) {
      //if (Serial2.read() == 0xAA) {
        payloadLength = Serial2.read();
        if (payloadLength > 169) return; 

        generatedChecksum = 0;        
        for (int i = 0; i < payloadLength; i++) {
          while (!Serial2.available()); 
          payloadData[i] = Serial2.read();
          generatedChecksum += payloadData[i];
        }

        while (!Serial2.available());
        checksum = Serial2.read();
        generatedChecksum = ~generatedChecksum; 

        if (checksum == generatedChecksum) {
          parseThinkGearData(payloadLength, payloadData);
        }
      //}
    }
  }
}

void parseThinkGearData(int len, int data[]) {
  int i = 0;
  while (i < len) {
    byte code = data[i++];
    
    if (code == 0x02) { 
      byte signalQuality = data[i++];
      Serial.printf("Calidad de Señal Freenove: %d (0 = Excelente, 200 = Desconectado)\n", signalQuality);
    } 
    else if (code == 0x04) { 
      byte attention = data[i++];
      Serial.printf("[🧠 Attention]: %d\n", attention);
    } 
    else if (code == 0x05) { 
      byte meditation = data[i++];
      Serial.printf("[🧘 Meditation]: %d\n", meditation);
    } 
    else if (code == 0x80) { 
      i++; 
      short rawValue = (data[i] << 8) | data[i+1];
      i += 2;
      Serial.printf("RAW:%d\n", rawValue); // Descomentar para visualizar en la herramienta Serial Plotter
    }
    else if (code == 0x83) { 
      i++; 
      i += 24; 
    }
    else {
      i++; 
    }
  }
}
