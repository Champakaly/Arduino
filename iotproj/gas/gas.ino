int sensorValue;


void setup()
{
  Serial.begin(9600); // sets the serial port to 9600
  pinMode(13, OUTPUT);
  
}

void loop()
{
  sensorValue = analogRead(0); // read analog input pin 0
 
  if (sensorValue > 400)
  {
    digitalWrite(13, HIGH);
  }
  else
    digitalWrite(13, LOW);
  Serial.println(sensorValue, DEC); // prints the value read

  delay(5000); // wait 100ms for next reading
}