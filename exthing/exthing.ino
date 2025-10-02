//-------------Electronics-project-hub>com-------------//
#include <DHT.h>
#include <SoftwareSerial.h>

#define DHTxxPIN 2
DHT dht(DHTxxPIN, DHT11);  // Specify the sensor type
SoftwareSerial mySerial(10, 11);

int ack;

void setup()
{
  Serial.begin(9600);
  mySerial.begin(115200);
}

void loop()
{
  ack = 0;
  int chk = dht.read();
  // switch (chk)
  // {
  //   case DHTLIB_ERROR_CONNECT:
  //     ack = 1;
  //     break;
  // }
  if (ack == 0)
  {
    Serial.print("Temperature(*C) = ");
    Serial.println(dht.readTemperature(), 0);  // Use readTemperature() instead of temperature
    Serial.print("Humidity(%) = ");
    Serial.println(dht.readHumidity(), 0);     // Use readHumidity() instead of humidity
    Serial.println("-------------------------");
    //------Sending Data to ESP8266--------//
    mySerial.print('*'); // Starting char
    mySerial.print(dht.readTemperature(), 0); // 2 digit data
    mySerial.print(dht.readHumidity(), 0);    // 2 digit data
    mySerial.println('#');                   // Ending char
    //------------------------------------//
    delay(2000);
  }
  if (ack == 1)
  {
    Serial.print("NO DATA");
    Serial.print("\n\n");
    delay(2000);
  }
}
//-------------Electronics-project-hub>com-------------//
