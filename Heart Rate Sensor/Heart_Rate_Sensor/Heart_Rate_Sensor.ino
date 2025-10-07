#include <Wire.h> 
#include <LiquidCrystal_I2C.h>
int sensorPin = A0;               // A0 is the input pin for the heart rate sensor
float sensorValue = 0;           // Variable to store the value coming from the sensor
int count = 9;
unsigned long starttime = 0;
unsigned long time1 = 0;
unsigned long time2 = 0;
int temptime = 0;
unsigned long tempo = 0;
int heartrate = 0;
boolean counted = false;
int threshold = 564;
int templcd =0;
LiquidCrystal_I2C lcd(0x3F, 16, 2);
void setup() {
Serial.begin(115200);
pinMode (LED_BUILTIN, OUTPUT);
lcd.init();
lcd.backlight();
lcd.print(" IOT Heart Rate");
lcd.setCursor(0, 1);
lcd.print("   Monitoring   ");
delay(2000);
}
void loop() {
lcd.clear();
temptime = 0;
templcd = 1;
starttime = millis();
while (millis()<starttime+10000)                   // Reading pulse sensor for 10 seconds
{
sensorValue = analogRead(sensorPin);
  //Serial.print ("sensorValue = ");
  //Serial.println (sensorValue); 
  if (sensorValue > threshold && counted == false)  // Threshold value is 550 (~ 2.7V)
   {
    if (temptime == 0)
    {
    time1 = millis();
    temptime = 1;
    }
    else if (temptime == 1)
    {
     time2 = millis();
     temptime = 0;
     tempo = time2 - time1;
    }
      yield();
    Serial.print("//////Tempo : ");
    Serial.println(tempo);
    Serial.println("   ");
      
      if(tempo < 200 )
    {  
      
      if ( templcd = 0)
      {
        lcd.clear();
      }
      
      lcd.setCursor(0, 0);
      lcd.print("Place Finger on");
      lcd.setCursor(0, 1);
      lcd.print("  Pulse Sensor  ");
      delay(20);
      heartrate = 0;
      count = 0;
      templcd = 0;
      delay(10);
    }
   // 
  else if (tempo > 400){
   //templcd = 0;
    count++;
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("BPM : ");
    lcd.setCursor(6, 0);
    lcd.print(heartrate);
    lcd.setCursor(0, 1);
    lcd.print("Count : ");
    lcd.setCursor(8, 1);
    lcd.print(count);
    digitalWrite (LED_BUILTIN,HIGH);
    delay (50);
    digitalWrite (LED_BUILTIN, LOW);
    templcd = 1;
    
    }
  
   // if(templcd == 0)
   // {
   
   // }
    Serial.print ("Data:");
    Serial.println (sensorValue);
    Serial.print ("count = ");
    Serial.println (count);
    counted = true;
   }
   
  else if (sensorValue < threshold)
    {
     counted = false;
     digitalWrite (LED_BUILTIN, LOW);
     }    
     yield(); 
   } 
   
  heartrate = count*6;  // Multiply the count by 6 to get beats per minute
  Serial.println ();
  Serial.print ("BPM = ");
  Serial.println (heartrate); // Display BPM in the Serial Monitor
  
  if(heartrate != 0)
  {

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("BPM : ");
    lcd.setCursor(6, 0);
    lcd.print(heartrate);
  }

  else if ( heartrate != 0 && heartrate < 50)
  {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Calibrating...");
    //lcd.setCursor(6, 0);
    //lcd.print(heartrate);
  }
  
  Serial.println ();
  delay(200);
count=0;
}
