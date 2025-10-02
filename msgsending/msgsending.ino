#include <SoftwareSerial.h>
const int btnPin = A0; // The button is connected to pin A0 of the Adruino board
int btnVal = 0;
//int flag = 0;
SoftwareSerial hc06(2,3);
 String voice; 
void setup(){
pinMode(btnPin,INPUT_PULLUP);
hc06.begin(9600);
pinMode(13, OUTPUT);  
Serial.begin(9600);
// Serial.begin(9600);
     // pinMode(13,OUTPUT);
   //   pinMode(12,OUTPUT);
    //  pinMode(11,OUTPUT);
}

//char Incoming_value = 0;

  void loop()
    {
      btnVal=analogRead(btnPin);
if(btnVal<200) // We press the push button
{
hc06.print("Hi my name is Arduino board "); //Send message to smartphone
delay(500);
}
Serial.print(Serial.available());

  while (Serial.available())
  { 
  delay(10); 
  char c = Serial.read(); 
  voice += c; 
  }  
  if (voice.length() > 0)
  {
    Serial.println(voice); 
       if(voice == "on")
       {
         digitalWrite(13, HIGH);
        }  
  if(voice == "off")
  {
   digitalWrite(13, LOW);
    } 
voice="";
}
// if(flag==0)
// {Serial.print(Serial.available());
// Serial.print("\n");
// }
// if(Serial.available()!=0)
// {
//   flag = 1;
// }


//       if(Serial.available() > 0)
//        {
//       Incoming_value = Serial.read();
//       Serial.print("check");
//       Serial.print(Incoming_value);
//       Serial.print("\n");
//       if(Incoming_value == '1')
//        {
//           digitalWrite(13,LOW);
//        }
//      else if(Incoming_value == '0')       
//         {  
//         digitalWrite(13, HIGH);   
//         }
  
 
//    }
 
 }




