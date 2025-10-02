#include <ESP8266WiFi.h>
#include "secrets.h"
#include "ThingSpeak.h"

char ssid[] = "Galaxy F23 5G6D11";   // your network SSID (name)
char pass[] = "smcy5156";   // your network password
int keyIndex = 0;            // your network key Index number (needed only for WEP)
WiFiClient client;

unsigned long myChannelNumber = 2404152;
const char *myWriteAPIKey = "HQ5IH37IZGSIXJFO";

void setup() {
  Serial.begin(115200);  // Initialize serial
  while (!Serial) {
    ; // wait for serial port to connect. Needed for Leonardo native USB port only
  }

  WiFi.mode(WIFI_STA);
  ThingSpeak.begin(client);  // Initialize ThingSpeak
}

void loop() {
  // Connect or reconnect to WiFi
  if (WiFi.status() != WL_CONNECTED) {
    Serial.print("Attempting to connect to SSID: ");
    Serial.println(SECRET_SSID);
    while (WiFi.status() != WL_CONNECTED) {
      WiFi.begin(ssid, pass);
      Serial.print(".");
      delay(5000);
    }
    Serial.println("\nConnected.");
  }

  // Read data from Arduino through Serial
  while (Serial.available() > 0) {
    String data = Serial.readStringUntil('\n');

    // Parse the data
// Example: Assuming the data format is "DATA,temperature,humidity,ldrStatus,soil,gas"
// Assuming the data format is "DATA,temperature,humidity,ldrStatus,soil,gas"
int index1 = data.indexOf(',') + 1;
int index2 = data.indexOf(',', index1);
int index3 = data.indexOf(',', index2 + 1) + 1;
int index4 = data.indexOf(',', index3);
int index5 = data.lastIndexOf(',') + 1;

float temperature = data.substring(index1, index2).toFloat();
float humidity = data.substring(index3, index4).toFloat();
int lightIntensity = data.substring(index2, index3).toInt();
int soilMoisture = data.substring(index4, index5).toInt();
int gasSensor = data.substring(index5).toInt();


Serial.print("Parsed Temperature: ");
Serial.println(temperature);
Serial.print("Parsed Humidity: ");
Serial.println(humidity);
// Add similar lines for other variables


    // Set the fields with the values
    ThingSpeak.setField(2, temperature);
    ThingSpeak.setField(5, humidity);
    ThingSpeak.setField(3, lightIntensity);
    ThingSpeak.setField(1, soilMoisture);
    ThingSpeak.setField(4, gasSensor);

    // Write to the ThingSpeak channel
    int x = ThingSpeak.writeFields(myChannelNumber, myWriteAPIKey);
    
    if (x == 200) {
      Serial.println("Channel update successful.");
    } else {
      Serial.println("Problem updating channel. HTTP error code " + String(x));
    }
  }

  delay(20000); // Wait 20 seconds to update the channel again
}
