/*
===============================================================================
Name:         head-demo
Version:      1.0.0
Author:       Alejandro Alonso Puig (https://github.com/aalonsopuig) + GPT
Date:         2026-04
License:      Apache 2.0
-------------------------------------------------------------------------------
Description:

Demo program for a robotic head with four servos.

This program uses the standard Arduino Servo library and is intended to create
a more natural demonstration sequence using only Arduino.

The system controls:

1. eyesX   -> horizontal eye movement
2. eyesY   -> vertical eye movement
3. jaw     -> mouth opening/closing
4. rothead -> head rotation left/right

The program combines head, eye and jaw movements to simulate simple behaviours
such as looking around, reacting, greeting and speaking.

IMPORTANT:
Each robotic head may require different calibration values. Do not exceed the
mechanical limits of each servo, as this may break 3D printed parts.

===============================================================================
*/

#include <Servo.h>

// -----------------------------------------------------------------------------
// Servo objects
// -----------------------------------------------------------------------------
Servo eyesX;
Servo eyesY;
Servo jaw;
Servo rothead;

// -----------------------------------------------------------------------------
// Arduino pins
// -----------------------------------------------------------------------------
const int PIN_EYES_X  = 2;
const int PIN_EYES_Y  = 3;
const int PIN_JAW     = 4;
const int PIN_ROTHEAD = 5;

// -----------------------------------------------------------------------------
// Servo positions in degrees
// Adjust these values for each robotic head
// -----------------------------------------------------------------------------

// eyesX
const int EYES_X_CENTER = 105;
const int EYES_X_RIGHT  = 164;
const int EYES_X_LEFT   = 60;

// eyesY
const int EYES_Y_CENTER = 90;
const int EYES_Y_DOWN   = 110;
const int EYES_Y_UP     = 70;

// jaw
const int JAW_CLOSED = 60;
const int JAW_OPEN   = 112;

// rothead
const int ROTHEAD_CENTER = 82;
const int ROTHEAD_RIGHT  = 60;
const int ROTHEAD_LEFT   = 110;

// -----------------------------------------------------------------------------
// Speed values
//
// Higher value = slower movement
// Lower value  = faster movement
// -----------------------------------------------------------------------------
const int SPEED_EYES_FAST    = 8;
const int SPEED_EYES_NORMAL  = 15;
const int SPEED_HEAD_SLOW    = 45;
const int SPEED_HEAD_NORMAL  = 30;
const int SPEED_JAW_FAST     = 100;

// -----------------------------------------------------------------------------
// Timing values
// -----------------------------------------------------------------------------
const int SHORT_PAUSE  = 300;
const int MEDIUM_PAUSE = 700;
const int LONG_PAUSE   = 1200;

// -----------------------------------------------------------------------------
// Current servo positions
// -----------------------------------------------------------------------------
int currentEyesX   = EYES_X_CENTER;
int currentEyesY   = EYES_Y_CENTER;
int currentJaw     = JAW_CLOSED;
int currentRothead = ROTHEAD_CENTER;

// -----------------------------------------------------------------------------
// moveServoSmooth()
//
// Moves one servo gradually from its current position to a target position.
// -----------------------------------------------------------------------------
void moveServoSmooth(Servo &servo, int &currentPosition, int targetPosition, int stepDelay) {

  if (currentPosition == targetPosition) {
    return;
  }

  int stepDirection;

  if (targetPosition > currentPosition) {
    stepDirection = 1;
  } else {
    stepDirection = -1;
  }

  while (currentPosition != targetPosition) {
    currentPosition = currentPosition + stepDirection;
    servo.write(currentPosition);
    delay(stepDelay);
  }
}

// -----------------------------------------------------------------------------
// moveTwoServosSmooth()
//
// Moves two servos at the same time in a simple coordinated way.
// This avoids the unnatural effect of moving one complete axis first and then
// the other one.
// -----------------------------------------------------------------------------
void moveTwoServosSmooth(
  Servo &servoA, int &currentA, int targetA,
  Servo &servoB, int &currentB, int targetB,
  int stepDelay
) {

  while (currentA != targetA || currentB != targetB) {

    if (currentA < targetA) {
      currentA++;
      servoA.write(currentA);
    } else if (currentA > targetA) {
      currentA--;
      servoA.write(currentA);
    }

    if (currentB < targetB) {
      currentB++;
      servoB.write(currentB);
    } else if (currentB > targetB) {
      currentB--;
      servoB.write(currentB);
    }

    delay(stepDelay);
  }
}

// -----------------------------------------------------------------------------
// moveEyes()
//
// Moves both eye servos together.
// -----------------------------------------------------------------------------
void moveEyes(int targetX, int targetY, int speedDelay) {

  moveTwoServosSmooth(
    eyesX, currentEyesX, targetX,
    eyesY, currentEyesY, targetY,
    speedDelay
  );
}

// -----------------------------------------------------------------------------
// returnToRest()
//
// Moves the full head to a neutral rest position.
// -----------------------------------------------------------------------------
void returnToRest() {

  moveEyes(EYES_X_CENTER, EYES_Y_CENTER, SPEED_EYES_NORMAL);

  moveServoSmooth(rothead, currentRothead, ROTHEAD_CENTER, SPEED_HEAD_NORMAL);

  moveServoSmooth(jaw, currentJaw, JAW_CLOSED, SPEED_EYES_FAST);

  delay(LONG_PAUSE);
}

// -----------------------------------------------------------------------------
// lookRight()
//
// Eyes move first, then the head follows. This is more natural than moving both
// at the same time from the beginning.
// -----------------------------------------------------------------------------
void lookRight() {

  moveEyes(EYES_X_RIGHT, EYES_Y_CENTER, SPEED_EYES_FAST);
  delay(SHORT_PAUSE);

  moveServoSmooth(rothead, currentRothead, ROTHEAD_RIGHT, SPEED_HEAD_SLOW);
  delay(MEDIUM_PAUSE);

  moveEyes(EYES_X_CENTER, EYES_Y_CENTER, SPEED_EYES_NORMAL);
  delay(SHORT_PAUSE);
}

// -----------------------------------------------------------------------------
// lookLeft()
//
// Eyes move first, then the head follows.
// -----------------------------------------------------------------------------
void lookLeft() {

  moveEyes(EYES_X_LEFT, EYES_Y_CENTER, SPEED_EYES_FAST);
  delay(SHORT_PAUSE);

  moveServoSmooth(rothead, currentRothead, ROTHEAD_LEFT, SPEED_HEAD_SLOW);
  delay(MEDIUM_PAUSE);

  moveEyes(EYES_X_CENTER, EYES_Y_CENTER, SPEED_EYES_NORMAL);
  delay(SHORT_PAUSE);
}

// -----------------------------------------------------------------------------
// lookUpAndDown()
//
// Simple vertical eye movement.
// -----------------------------------------------------------------------------
void lookUpAndDown() {

  moveEyes(EYES_X_CENTER, EYES_Y_UP, SPEED_EYES_NORMAL);
  delay(MEDIUM_PAUSE);

  moveEyes(EYES_X_CENTER, EYES_Y_DOWN, SPEED_EYES_NORMAL);
  delay(MEDIUM_PAUSE);

  moveEyes(EYES_X_CENTER, EYES_Y_CENTER, SPEED_EYES_NORMAL);
  delay(SHORT_PAUSE);
}

// -----------------------------------------------------------------------------
// speak()
//
// Opens and closes the jaw several times to simulate speech.
// The delays are intentionally varied to make the movement less repetitive.
// -----------------------------------------------------------------------------
void speak(int repetitions) {

  for (int i = 0; i < repetitions; i++) {

    jaw.write(JAW_OPEN);
    currentJaw = JAW_OPEN;
    delay(120 + (i % 3) * 40);

    jaw.write(JAW_CLOSED);
    currentJaw = JAW_CLOSED;
    delay(100 + (i % 2) * 50);
  }

  delay(SHORT_PAUSE);
}

// -----------------------------------------------------------------------------
// sayHello()
//
// Simulates a greeting using head motion and jaw movement.
// -----------------------------------------------------------------------------
void sayHello() {

  moveServoSmooth(rothead, currentRothead, ROTHEAD_CENTER, SPEED_HEAD_NORMAL);
  delay(SHORT_PAUSE);

  speak(3);

  moveServoSmooth(rothead, currentRothead, ROTHEAD_RIGHT, SPEED_HEAD_NORMAL);
  delay(SHORT_PAUSE);

  moveServoSmooth(rothead, currentRothead, ROTHEAD_LEFT, SPEED_HEAD_NORMAL);
  delay(SHORT_PAUSE);

  moveServoSmooth(rothead, currentRothead, ROTHEAD_CENTER, SPEED_HEAD_NORMAL);
  delay(MEDIUM_PAUSE);
}

// -----------------------------------------------------------------------------
// curiousLook()
//
// Simulates a small curious movement by combining eyes and head.
// -----------------------------------------------------------------------------
void curiousLook() {

  moveEyes(EYES_X_RIGHT, EYES_Y_UP, SPEED_EYES_FAST);
  delay(SHORT_PAUSE);

  moveServoSmooth(rothead, currentRothead, ROTHEAD_RIGHT, SPEED_HEAD_SLOW);
  delay(MEDIUM_PAUSE);

  speak(2);

  moveEyes(EYES_X_LEFT, EYES_Y_CENTER, SPEED_EYES_FAST);
  delay(SHORT_PAUSE);

  moveServoSmooth(rothead, currentRothead, ROTHEAD_LEFT, SPEED_HEAD_SLOW);
  delay(MEDIUM_PAUSE);

  moveEyes(EYES_X_CENTER, EYES_Y_CENTER, SPEED_EYES_NORMAL);
  moveServoSmooth(rothead, currentRothead, ROTHEAD_CENTER, SPEED_HEAD_NORMAL);

  delay(MEDIUM_PAUSE);
}

// -----------------------------------------------------------------------------
// smallLifeMotion()
//
// Small micro-movements around the rest position.
// This gives the head a less static appearance.
// -----------------------------------------------------------------------------
void smallLifeMotion() {

  moveEyes(EYES_X_CENTER + 8, EYES_Y_CENTER, SPEED_EYES_NORMAL);
  delay(SHORT_PAUSE);

  moveEyes(EYES_X_CENTER - 8, EYES_Y_CENTER + 5, SPEED_EYES_NORMAL);
  delay(SHORT_PAUSE);

  moveEyes(EYES_X_CENTER, EYES_Y_CENTER, SPEED_EYES_NORMAL);
  delay(SHORT_PAUSE);

  moveServoSmooth(rothead, currentRothead, ROTHEAD_CENTER + 5, SPEED_HEAD_SLOW);
  delay(SHORT_PAUSE);

  moveServoSmooth(rothead, currentRothead, ROTHEAD_CENTER - 5, SPEED_HEAD_SLOW);
  delay(SHORT_PAUSE);

  moveServoSmooth(rothead, currentRothead, ROTHEAD_CENTER, SPEED_HEAD_SLOW);
  delay(MEDIUM_PAUSE);
}

// -----------------------------------------------------------------------------
// setup()
// -----------------------------------------------------------------------------
void setup() {

  eyesX.attach(PIN_EYES_X);
  eyesY.attach(PIN_EYES_Y);
  jaw.attach(PIN_JAW);
  rothead.attach(PIN_ROTHEAD);

  eyesX.write(EYES_X_CENTER);
  eyesY.write(EYES_Y_CENTER);
  jaw.write(JAW_CLOSED);
  rothead.write(ROTHEAD_CENTER);

  currentEyesX   = EYES_X_CENTER;
  currentEyesY   = EYES_Y_CENTER;
  currentJaw     = JAW_CLOSED;
  currentRothead = ROTHEAD_CENTER;

  delay(2000);
}

// -----------------------------------------------------------------------------
// loop()
// -----------------------------------------------------------------------------
void loop() {

  returnToRest();

  lookRight();

  returnToRest();

  lookLeft();

  returnToRest();

  sayHello();

  lookUpAndDown();

  curiousLook();

  smallLifeMotion();

  speak(6);

  returnToRest();
}
