#include <HardwareSerial.h>
#include <Arduino.h>

HardwareSerial sensorSerial(1);

const int RX_PIN = 44;   // Board RXD -> sensor TX (green)
const int TX_PIN = 43;   // Board TXD -> sensor RX (blue)

unsigned long previousTime = 0, currentTime;

void setup() {
  Serial.begin(115200);
  
  delay(2000);

  Serial.println("--- ESP32 test start ---");
  
  sensorSerial.begin(115200, SERIAL_8N1, RX_PIN, TX_PIN);

  Serial.println("Listening for sensor bytes on RX=44, TX=43");
  
}

void loop() {
  currentTime = millis();

  if (currentTime - previousTime >= 100){ // 
    previousTime = currentTime;
    read_sensor();
  }
}

void read_sensor(){
  if (sensorSerial.available() >= 4) { // if the bytes are greater than 4 continue;
    if (sensorSerial.read() != 0xFF) { // this returns bytes that arent equal to 255 
        return;
      }
  
    uint8_t high = sensorSerial.read();
    uint8_t low  = sensorSerial.read();
    uint8_t sum  = sensorSerial.read();

    if ((uint8_t)(0xFF + high + low) == sum) {
      uint16_t distance = high * 256 + low;

      if (distance == 0xFFFD){
        Serial.println("No object detected");
        } else if (distance == 0xFFFE){ 
          Serial.println("Interference");
        } else {
        Serial.print("Distance: ");
        Serial.print(distance);
        Serial.println(" mm");
      }
    }
  }
}