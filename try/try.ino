#include <ESP8266WiFi.h>
#include <SoftwareSerial.h>

// Define your WiFi credentials
const char* ssid = "Galaxy F23 5G6D11";
const char* password = "smcy5156";

// ThingSpeak API key and channel number
const char* apiKey = "HQ5IH37IZGSIXJFO";
const char* thingSpeakAddress = "api.thingspeak.com";

SoftwareSerial arduinoSerial(4, 5); // RX, TX pins on NodeMCU (D2, D1)

void setup() {
  Serial.begin(115200); // initialize the serial communication for debugging
  arduinoSerial.begin(9600); // initialize the SoftwareSerial connection to Arduino

  // Connect to Wi-Fi
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connecting to WiFi...");
  }
  Serial.println("Connected to WiFi");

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

  // Send data to ThingSpeak
  if (WiFi.status() == WL_CONNECTED) {
    sendToThingSpeak();
  }

  delay(10000); // Adjusted delay for ThingSpeak update interval (15 seconds)
}

void sendToThingSpeak() {
  String data = "";
  while (arduinoSerial.available()) {
    data += (char)arduinoSerial.read();
    delay(5); // Allow the data to be fully received
  }

  // Create a client object
  WiFiClient client;

  // Create the HTTP request string
  String request = "GET /update?api_key=";
  request += apiKey;
  request += "&field2="; // Temperature field
  request += data.substring(data.indexOf(',') + 1, data.indexOf(',', data.indexOf(',') + 1));
  request += "&field5="; // Humidity field
  request += data.substring(data.indexOf(',', data.indexOf(',') + 1) + 1, data.indexOf(',', data.indexOf(',', data.indexOf(',') + 1) + 1));
  request += "&field3="; // LDR Status field
  request += data.substring(data.indexOf(',', data.indexOf(',', data.indexOf(',', data.indexOf(',') + 1) + 1) + 1) + 1, data.indexOf(',', data.indexOf(',', data.indexOf(',', data.indexOf(',', data.indexOf(',') + 1) + 1) + 1) + 1));
  request += "&field1="; // Soil Sensor field
  request += data.substring(data.indexOf(',', data.indexOf(',', data.indexOf(',', data.indexOf(',', data.indexOf(',') + 1) + 1) + 1) + 1) + 1, data.indexOf(',', data.indexOf(',', data.indexOf(',', data.indexOf(',', data.indexOf(',', data.indexOf(',') + 1) + 1) + 1) + 1) + 1));
  request += "&field4="; // Gas Value field
  request += data.substring(data.lastIndexOf(',') + 1);
  request += " HTTP/1.1\r\n";
  request += "Host: " + String(thingSpeakAddress) + "\r\n";
  request += "Connection: close\r\n\r\n";
  

  // Send the HTTP request
  if (client.connect(thingSpeakAddress, 80)) {
    client.print(request);
    delay(10);
    client.stop();
  }
}
