#include <SoftwareSerial.h>

SoftwareSerial arduinoSerial(4, 5); // RX, TX pins on NodeMCU (D2, D1)

void setup() {
  Serial.begin(115200); // initialize the serial communication for debugging
  arduinoSerial.begin(9600); // initialize the SoftwareSerial connection to Arduino

  // Other setup code, if any
}

void loop() {
  if (arduinoSerial.available()) {
    // If data is available to read from Arduino
    char receivedChar = arduinoSerial.read();
    Serial.print(receivedChar); // Print received data to the serial monitor of NodeMCU
    // Process the received data as needed
  }

  // Other loop code, if any
}
