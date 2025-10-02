#include "DHT.h"
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <SoftwareSerial.h>

#define DHTPIN 7
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

SoftwareSerial mySerial(3, 4);  // RX, TX for SoftwareSerial

LiquidCrystal_I2C lcd(0x27, 16, 2); // set the LCD address to 0x27 for a 16 chars and 2 line display

const int ledPin = 12;
const int ldrPin = A0;
#define soil A1
#define MQ2pin A2

#include <Servo.h>;
Servo myservo; // create servo object to control a servo
// twelve servo objects can be created on most boards
int pos = 0; // variable to store the servo position

void setup()
{
  myservo.attach(9); 
  Serial.begin(9600);
  mySerial.begin(9600);  // Initialize SoftwareSerial
  Serial.println(F("DHTxx test!"));
  dht.begin();

  lcd.init(); // initialize the lcd
  lcd.backlight(); // Print a message to the LCD.

  pinMode(ledPin, OUTPUT);
  pinMode(ldrPin, INPUT);

  pinMode(11, OUTPUT);


  Serial.println("MQ2 warming up!");
}

void loop()
{
  delay(1000); // Adjusted delay for reading DHT sensor

  float h = dht.readHumidity();
  float t = dht.readTemperature();
  float f = dht.readTemperature(true);
  if (isnan(h) || isnan(t) || isnan(f))
  {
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

  lcd.setCursor(0, 0);
  lcd.print(t);
  lcd.setCursor(6, 0);
  lcd.print(h);

  int ldrStatus = analogRead(ldrPin);
  Serial.print("LDR Status: ");
  Serial.print(ldrStatus);
  Serial.print("\n");
  if (ldrStatus <= 500)
  {
    digitalWrite(ledPin, LOW);
  }
  else
  {
    digitalWrite(ledPin, HIGH);
  }

  int soilValue = analogRead(soil);
  Serial.print("Soil Sensor: ");
  Serial.print(soilValue);
  Serial.print("\n");
  if(soilValue>550){
    {
for (pos = 0; pos < 180; pos += 1) { 
myservo.write(pos); 
delay(15); // waits 15ms for the servo to reach the position
}
for (pos = 180; pos < 0; pos -= 1) { 
myservo.write(pos); 
delay(15);
}
}
  }
  lcd.setCursor(0, 1);
  lcd.print(soilValue);

  delay(1000); // Adjusted delay for soil sensor reading

  int gas = analogRead(MQ2pin);
  Serial.print("Gas Value: ");
  Serial.print(gas);
  if (gas > 200)
  {
    Serial.print(" | Smoke detected!");
    digitalWrite(11, HIGH);
  }
  else{
    digitalWrite(11, LOW);
  }
  Serial.print("\n");

  // Serial communication with ESP8266
  Serial.print("DATA,");
  Serial.print(t);
  Serial.print(",");
  Serial.print(h);
  Serial.print(",");
  Serial.print(ldrStatus);
  Serial.print(",");
  Serial.print(soilValue);
  Serial.print(",");
  Serial.println(gas);

  // SoftwareSerial communication
  mySerial.print("DATA,");
  mySerial.print(t);
  mySerial.print(",");
  mySerial.print(h);
  mySerial.print(",");
  mySerial.print(ldrStatus);
  mySerial.print(",");
  mySerial.print(soilValue);
  mySerial.print(",");
  mySerial.println(gas);

  delay(1000); // Adjusted delay at the end of loop
}
