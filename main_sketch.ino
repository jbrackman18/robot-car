#include <Servo.h>
//#include <IRremote.hpp>
#include <Stepper.h>

Servo robot_servo;

const int stepsPerRev = 2048; // total steps per revolution
const int rpm = 10; // 12 top speed for the stepper motors; any higher causes a stall
Stepper leftWheel (stepsPerRev, 4, 6, 5, 7);
Stepper rightWheel (stepsPerRev, A0, A2, A1, A3);

const int ULT_TRIGGER = A4, ULT_ECHO = A5;
const int SERVO_PIN = 9, IR_RECEIVER_PIN = 3;

const float available_path = 40.0;

float distance = 0;

unsigned long lastTriggerTime = 0, currentTime, duration = 0;
unsigned long servoMoveTime = 0, turnStartTime = 0;

float leftDistance = 0;
float rightDistance = 0;

enum State {MOVE_FORWARD,SCAN_LEFT,WAIT_LEFT,SCAN_RIGHT,WAIT_RIGHT,
            TURN_LEFT,TURN_RIGHT,START_TURN_LEFT,
            START_TURN_RIGHT, START_UTURN, UTURN};

State robot_state = MOVE_FORWARD;


void setup() {
  delay(2000);
  robot_servo.attach(SERVO_PIN);
  robot_servo.write(80);
  pinMode(ULT_TRIGGER, OUTPUT);
  pinMode(ULT_ECHO, INPUT);
  //IrReceiver.begin(IR_RECEIVER_PIN, ENABLE_LED_FEEDBACK);
  leftWheel.setSpeed(rpm);
  rightWheel.setSpeed(rpm);
  Serial.begin(9600);
}

void loop() {
  currentTime = millis();
  
  switch(robot_state) {
      case MOVE_FORWARD:
        if(currentTime - lastTriggerTime >= 60) {
          lastTriggerTime = currentTime;
          triggerSensor();
        }

        if(distance > 0 && distance < 30) {
            robot_state = SCAN_LEFT;
        } else {
          moveForward();
        }

        break;

      case SCAN_LEFT:
        robot_servo.write(30);
        servoMoveTime = currentTime;
        robot_state = WAIT_LEFT;
        break;

      case WAIT_LEFT:
        if(currentTime - lastTriggerTime >= 60) {
          lastTriggerTime = currentTime;
          triggerSensor();
        }
        if(currentTime - servoMoveTime >= 1000) {
            leftDistance = distance;
            robot_state = SCAN_RIGHT;
        }
        break;

      case SCAN_RIGHT:
          robot_servo.write(130);
          servoMoveTime = currentTime;
          robot_state = WAIT_RIGHT;
          break;

      case WAIT_RIGHT:
        if(currentTime - lastTriggerTime >= 60) {
          lastTriggerTime = currentTime;
          triggerSensor();
        }
        if(currentTime - servoMoveTime >= 1000) {
            rightDistance = distance;
            if (rightDistance > leftDistance && rightDistance > available_path) {
              robot_state = START_TURN_LEFT;
            }
            else if(rightDistance < leftDistance && leftDistance > available_path) {
              robot_state = START_TURN_RIGHT;
            }
            else{
              robot_state = START_UTURN;
            }
        }
        break;
      case START_TURN_LEFT:
        turnStartTime = currentTime;
        
        robot_state = TURN_LEFT;

        break;
      case TURN_LEFT:
        turnLeft();
        if (currentTime - turnStartTime >= 1650){
          robot_servo.write(80); // center sensor
          robot_state = MOVE_FORWARD;
        }
        break;

      case START_TURN_RIGHT:
        turnStartTime = currentTime;
        
        robot_state = TURN_RIGHT;

        break;
      case TURN_RIGHT:
        turnRight();
        if (currentTime - turnStartTime >= 1650){
          robot_servo.write(80); // center sensor
          robot_state = MOVE_FORWARD;
        }
        break;
      case START_UTURN:
        turnStartTime = currentTime;

        robot_state = UTURN;

        break;
      case UTURN:

        turnRight();

        if(currentTime - turnStartTime >= 3500){

            robot_servo.write(80);

            robot_state = MOVE_FORWARD;
        }

        break;
  }
}

void triggerSensor(){
  digitalWrite(ULT_TRIGGER, LOW);
  delayMicroseconds(2);
  digitalWrite(ULT_TRIGGER, HIGH);
  delayMicroseconds(10);
  digitalWrite(ULT_TRIGGER, LOW);

  duration = pulseIn(ULT_ECHO, HIGH,25000);
  distance = (duration * .0343) / 2;
  Serial.print("Distance: ");
  Serial.println(distance);
}

// void irReceiverDecode(){
//   if (IrReceiver.decode()) {
//     Serial.print("IR Command: ");
//     Serial.println(IrReceiver.decodedIRData.command, HEX);
//     IrReceiver.resume();
//   }
// }

void moveForward() {
  leftWheel.step(1);
  rightWheel.step(-1);
}

void turnLeft() {
  leftWheel.step(-1);
  rightWheel.step(-1);
}

void turnRight() {
  leftWheel.step(1);
  rightWheel.step(1);
}
