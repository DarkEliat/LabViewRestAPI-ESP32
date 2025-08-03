#include <Arduino.h>
#include <ESP32Servo.h>

Servo myServo;
const int servoPin = 13;  // GPIO pin for servo control

void setup() 
{
  Serial.begin(115200);  // initialize serial communication
  myServo.attach(servoPin);  // attaches the servo on the servoPin
  
  // Move to starting position
  myServo.write(90);  // move to middle position (90 degrees)
  delay(1000);  // wait for the servo to reach the position
}

void loop() 
{
  // Example movement pattern
  // Move from 0 to 180 degrees
  for(int position = 0; position <= 180; position += 1) 
  {
    myServo.write(position);
    delay(15);  // wait for the servo to reach position
  }
  
  // Move from 180 to 0 degrees
  for(int position = 180; position >= 0; position -= 1) 
  {
    myServo.write(position);
    delay(15);  // wait for the servo to reach position
  }
  
  delay(1000);  // wait a second before repeating
}