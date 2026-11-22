#include <Stepper.h>


const int stepsPerRev = 2048; // total steps per revolution
const int rpm = 10; // 12 top speed for the stepper motors; any higher causes a stall
Stepper leftWheel (stepsPerRev, 4, 6, 5, 7);
Stepper rightWheel (stepsPerRev, A0, A2, A1, A3);

void leftTurn() {
  // function for turning left
  leftWheel.step(-1);
  rightWheel.step(-1);
}

void rightTurn() {
  // function for turning right
  leftWheel.step(1);
  rightWheel.step(1);
}

void setup() {
  delay(2000);
  Serial.begin(9600);
  leftWheel.setSpeed(rpm);
  rightWheel.setSpeed(rpm);

}

void loop() {
  
  // if button gets pressed, start moving forward
  leftWheel.step(1); // increase # of steps to increase speed?
  rightWheel.step(-1);


  //leftTurn();
  //rightTurn();
}
