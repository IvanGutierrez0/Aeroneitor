/**
* Título:             BCI.ino
* Plataforma:         ESP32 Wrover Module 
* Desarrollado por:   Iván Gutiérrez García
*
* Fecha: 25/11/2026
*
* Funcionalidad: Es un programa diseñado para establecer una conexión Bluetooth con un módulo TGAM
* Thinkgear 1.0 y recibir las tramas enviadas por el módulo. Una vez recibidas, comprueba que la
* checksum sea correcta y analiza cada código del mensaje. Por cada código, se muestra este junto
* a los datos que acarrea dicho código.
*
*/

#include "BluetoothSerial.h"

//Tasa de Baudios de la interfaz serie
#define BAUD_RATE 115200

//Códigos marcadores reservados por TGAM
#define SYNC 0xAA
#define EXCODE 0x55
#define MULTIBYTE 0x80

//Tamaño máximo de los datos de la trama
#define MAX_PAYLOAD 170

//Variables para la recepción de la trama
unsigned char payload[MAX_PAYLOAD];   //Array donde se almacena la trama
unsigned char pLength;                //Longitud de la trama
int checksum;                         //Checksum de la trama recibida

//Constantes dedicadas a la conexión Bluetooth
const char* HC05_NAME = "XINWEILAI";  //Nombre del módulo TGAM
const char* HC05_PIN  = "0000";       //Pin del módulo TGAM (por defecto es 0000 o 1234)

//Objeto para gestionar la conexión Bluetooth serie
BluetoothSerial SerialBT;

/**
 * @brief Función para analizar los datos de la trama
 * @param *payload puntero al array de bytes que contiene los datos
 * @param pLength  entero de 8 bits que contiene la longitud del array de datos payload
 */
void parsePayload( unsigned char *payload, unsigned char pLength ) {
  unsigned char bytesParsed = 0;    //Número de bytes analizados hasta el momento
  unsigned char code;               //Código de la sección de datos que se está analizando
  unsigned char length;             //Tamaño de la sección de datos que se está analizando
  unsigned char extendedCodeLevel;  //Indica, junto con el código, el tipo de datos en la sección 
  
  //Continuamos hasta que la trama se ha leído completamente
  while( bytesParsed < pLength ) {
    extendedCodeLevel = 0;

    //Identificamos el extendedCodeLevel de la sección
    while( payload[bytesParsed] == EXCODE ) {
      extendedCodeLevel++;
      bytesParsed++;
    }

    //Obtenemos el código de la sección
    code = payload[bytesParsed++];
    
    //Cambiar la longitud en caso de tener varios bytes
    if( code & MULTIBYTE ) length = payload[bytesParsed++];
    else length = 1;
    
    //Mostramos en la terminal serie los datos obtenidos de la sección
    Serial.printf( "EXCODE level: %d CODE: 0x%02X length: %d\n", extendedCodeLevel, code, length );
    Serial.printf( "Data value(s):" );
    for( int i=0; i<length; i++ ) {
      Serial.printf( " %02X", payload[bytesParsed+i] & 0xFF );
    }
    Serial.printf( "\n" );

    bytesParsed += length;
  }
}

void setup() {
  //Inicializamos la interfaz serie con el ordenador
  Serial.begin(BAUD_RATE);
  while( !Serial );

  //Inicializamos la interfaz Bluetooth con el módulo TGAM
  SerialBT.setPin( HC05_PIN, strlen(HC05_PIN) );
  
  if ( !SerialBT.begin("TGAM_Client", true) ) {
    Serial.println( "BluetoothSerial failed" );
    while( true );
  }

  //Conectamos el ESP32 con el módulo TGAM
  if ( !SerialBT.connect(HC05_NAME) ){
    Serial.println( "Bluetooth connection failed" );
    while( true );
  }
}

void loop() {
  //Leeemos y comprobamos el primer preámbulo
  if( SerialBT.available() ){
    uint8_t read = SerialBT.read();
    if( read == SYNC ){
      
      //Leemos y comprobamos el segundo preámbulo
      while(!SerialBT.available());
      read = SerialBT.read();
      if( read == SYNC ){
        
        //Leemos y guradamos el tamaño de trama
        do{
          while( !SerialBT.available() );
          pLength = SerialBT.read();
        }while( pLength == MAX_PAYLOAD );

        //Comprobamos que el tamaño de trama esté dentro de los límites
        if( pLength < MAX_PAYLOAD ){
          
          //Leemos y almacenamos el resto de la trama
          for( int i = 0; i < pLength; i++ ){
            while(!SerialBT.available());
            payload[i] = SerialBT.read();
          }

          //Calculamos la checksum de la trama recibida
          checksum = 0;
          for( int i=0; i<pLength; i++ )checksum += payload[i];
          
          checksum &= 0xFF;
          checksum = ~checksum & 0xFF;

          //Leemos la checksum de la trama recibida
          while( !SerialBT.available() );
          read = SerialBT.read();
          
          //En caso de ser iguales, procedemos a analizar la trama
          if( read == checksum ){
            parsePayload( payload, pLength );    
          }
        }
      }
    }
  }
}
