#include <SoftwareSerial.h>
SoftwareSerial mySerial(2,3);
#include "DHT.h"
#define DHTPIN 7
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

  const int ledPin = 13;  
  const int ldrPin = A0; 

    #define soil A1

      #define MQ2pin A2 
        

void setup() {
  Serial.begin(9600);
  Serial.println(F("DHTxx test!"));
  dht.begin();

    pinMode(ledPin, OUTPUT); 
    pinMode(ldrPin,   INPUT);  

      Serial.println("MQ2 warming up!"); 

       mySerial.begin(115200);
        
}

void loop() {
  delay(2000);
  float h = dht.readHumidity();
  float t = dht.readTemperature();
  float f = dht.readTemperature(true);
  if (isnan(h) || isnan(t) || isnan(f)) {
    Serial.println(F("Failed to read from DHT sensor!"));
    return;
  }
  float hif = dht.computeHeatIndex(f, h);
  float hic = dht.computeHeatIndex(t, h, false);
  Serial.print(F("Humidity: "));
  Serial.print(h);
  Serial.print(F("%  Temperature: "));
  Serial.print(t);
  Serial.print(F("°C "));
  Serial.print(f);
  Serial.print(F("°F  Heat index: "));
  Serial.print(hic);
  Serial.print(F("°C "));
  Serial.print(hif);
  Serial.println(F("°F"));
  Serial.print("\n");

    int   ldrStatus = analogRead(ldrPin);
    Serial.print("LDR Status: ");
    Serial.print(ldrStatus);
    Serial.print("\n");
    if (ldrStatus <=500) 
    { digitalWrite(ledPin, HIGH); }
    else 
    { digitalWrite(ledPin, LOW);  }

      int soil = analogRead(soil);
      Serial.print("Soil Sensor: ");
      Serial.print(soil);
      Serial.print("\n");
      delay(1000);

        delay(18000);
        int gas = analogRead(MQ2pin); 
        Serial.print("Gas Value: "); 
        Serial.print(gas); 
        if(gas > 100) 
        { Serial.print(" | Smoke detected!");  } 
        Serial.print("\n");

          // //------Sending Data to ESP8266--------//
          mySerial.print('*'); // Starting char
          mySerial.print(t, 0); //2 digit data
          mySerial.print(h, 0); //2 digit data
          // mySerial.print(ldrStatus); // LDR data
          // mySerial.print(soil); // Soil sensor data
          // mySerial.print(gas); // Gas sensor data
          mySerial.println('#'); // Ending char
          // //------------------------------------//
           delay(2000);

  
}
