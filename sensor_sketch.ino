#include <Servo.h>
#include <IRremote.hpp>

Servo robot_servo;

const int ULT_TRIGGER = A4, ULT_ECHO = A5;
const int SERVO_PIN = 9, IR_RECEIVER_PIN = 3;
int servo_value, currentPos = 0, direction = 1;

float duration = 0, distance = 0;

unsigned long lastTriggerTime = 0, currentTime;
unsigned long secondTriggerTime = 0, currentTime_2;


void setup() {
  robot_servo.attach(SERVO_PIN);
  pinMode(ULT_TRIGGER, OUTPUT);
  pinMode(ULT_ECHO, INPUT);
  
  IrReceiver.begin(IR_RECEIVER_PIN, ENABLE_LED_FEEDBACK);

  Serial.begin(9600);
}

void loop() {
  currentTime = millis();
  currentTime_2 = millis();

  if (currentTime - lastTriggerTime >=  60){
    lastTriggerTime = currentTime;
    triggerSensor();
  }

  if (currentTime_2 - secondTriggerTime >= 15){
    secondTriggerTime = currentTime_2;
    servoSweep();
  }


}

void triggerSensor(){
  digitalWrite(ULT_TRIGGER, LOW);
  delayMicroseconds(2);
  digitalWrite(ULT_TRIGGER, HIGH);
  delayMicroseconds(10);
  digitalWrite(ULT_TRIGGER, LOW);

  duration = pulseIn(ULT_ECHO, HIGH,30000);
  distance = (duration * .0343) / 2;
  Serial.print("Distance: ");
  Serial.println(distance);
}

/*
servoSweep()

Written By Jefferson Brackman

This function takes our servo and writes its current position called currentPos.
From there it takes the direction variable direction = 1 and adds the position to the currentPos variable
currentPos = 0
From there it just checks if the direction is greater than or less than 130 and then sets our current position
equal to 130 and subtracts it by one which makes our else if statement true running that block of code.
In total the function sweeps back and forth from 30 degrees to 130 degrees.
*/

void servoSweep(){

  robot_servo.write(currentPos);

  currentPos = currentPos + direction;

  if (currentPos >= 130){
    currentPos = 130;
    direction = -1;
  }
  else if (currentPos <= 30){
    currentPos = 30;
    direction = 1;
  }
}

void irReceiverDecode(){
  
}