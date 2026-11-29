#include <Stepper.h>
#include <Servo.h>
//#include <IRremote.hpp>

Servo robot_servo;

const int stepsPerRev = 2048; // total steps per revolution
const int rpm = 10; // 12 top speed for the stepper motors; any higher causes a stall
Stepper leftWheel (stepsPerRev, 4, 6, 5, 7);
Stepper rightWheel (stepsPerRev, A0, A2, A1, A3);

const int ULT_TRIGGER = A4, ULT_ECHO = A5;
const int SERVO_PIN = 9, IR_RECEIVER_PIN = 3;
int servo_value, currentPos = 0, direction = 1;

float duration = 0, distance = 0;

unsigned long lastTriggerTime = 0, currentTime;
unsigned long secondTriggerTime = 0, currentTime_2;

enum State {forward, stop, left, right};
// global state variable
State state = forward;

// variable for scanning
bool scan = false;

bool checkLeft() {
  // insert function to turn sensor left
  while (currentPos > 30) {
    servoSweep();
  }

  // check for a wall, if there is no wall nearby, return true
  // else return false
  triggerSensor();
  if (distance > 28) {
    return true;
  }
  else {
    return false;
  }
}

bool checkRight() {
  // insert function to turn sensor right
  while (currentPos < 130) {
    servoSweep();
  }

  // check for a wall, if there is no wall nearby, return true
  // else return false
  triggerSensor();
  if (distance > 28) {
    return true;
  }
  else {
    return false;
  }
}

void setup() {
  delay(2000);
  leftWheel.setSpeed(rpm);
  rightWheel.setSpeed(rpm);

  pinMode(ULT_TRIGGER, OUTPUT);
  pinMode(ULT_ECHO, INPUT);

  robot_servo.attach(SERVO_PIN);
  //IrReceiver.begin(IR_RECEIVER_PIN, ENABLE_LED_FEEDBACK);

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

// if car senses a wall is too close, stop, look left & right
  if (distance < 20 && scan == false) { // is 20 a good # to check for an approaching wall?
    state = stop;
  }
  else if (scan == true) {
    if (checkLeft()) {
      state = left;
    }
    else if (checkRight()) {
      state = right;
    }

    scan = false;
  }
  else {
    state = forward;
  }
  

  switch (state) {
    case forward:
    moveForward();
    break;
    case stop:
    scan = true;
    break;
    case left:
    turnLeft();
    break;
    case right:
    turnRight();

  }
 
}

// move the car forward
void moveForward() {
  leftWheel.step(1);
  rightWheel.step(-1);
}

// turn car left
void turnLeft() {
  while (currentTime - millis() < 20) { // *test to see how long is a 90 degree turn
    leftWheel.step(-1);
  rightWheel.step(-1);
  }
}

// turn car right
void turnRight() {
  while (currentTime - millis() < 20) {
    leftWheel.step(1);
  rightWheel.step(1);
  }
}

// trigger the sensor to check for a wall
void triggerSensor(){
  digitalWrite(ULT_TRIGGER, LOW);
  delayMicroseconds(2);
  digitalWrite(ULT_TRIGGER, HIGH);
  delayMicroseconds(10);
  digitalWrite(ULT_TRIGGER, LOW);

  duration = pulseIn(ULT_ECHO, HIGH);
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
