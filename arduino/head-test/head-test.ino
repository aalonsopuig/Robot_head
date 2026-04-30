/*
===============================================================================
Name:         head-test
Version:      1.0.0
Author:       Alejandro Alonso Puig (https://github.com/aalonsopuig) + GPT
Date:         2026-04
License:      Apache 2.0
-------------------------------------------------------------------------------
Description:

Basic test program for a robotic head with four servos.

This program uses the standard Arduino Servo library and is intentionally simple.
It tests the four servos installed in the robotic head:

1. eyesX   -> horizontal eye movement
2. eyesY   -> vertical eye movement
3. jaw     -> mouth opening/closing
4. rothead -> head rotation left/right

The program moves the servos through a basic demonstration sequence and uses a
simple step-by-step movement function to reduce abrupt motion.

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
// Timing configuration
// -----------------------------------------------------------------------------
const int PAUSE = 1000;

// Higher value = slower movement. Lower value = faster movement.
const int SPEED_EYES    = 15;
const int SPEED_JAW     = 0;     // Maximum speed for talking movement
const int SPEED_ROTHEAD = 40;

// -----------------------------------------------------------------------------
// Servo positions in degrees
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
// Current servo positions
// -----------------------------------------------------------------------------
int currentEyesX   = EYES_X_CENTER;
int currentEyesY   = EYES_Y_CENTER;
int currentJaw     = JAW_CLOSED;
int currentRothead = ROTHEAD_CENTER;

// -----------------------------------------------------------------------------
// moveServoSmooth()
//
// Moves one servo gradually from the current position to the target position.
// stepDelay controls movement speed.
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
// talkJaw()
//
// Opens and closes the jaw several times to simulate simple speech.
// This movement is intentionally fast.
// -----------------------------------------------------------------------------
void talkJaw() {

  for (int i = 0; i < 3; i++) {
    jaw.write(JAW_OPEN);
    currentJaw = JAW_OPEN;
    delay(180);

    jaw.write(JAW_CLOSED);
    currentJaw = JAW_CLOSED;
    delay(180);
  }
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

  // Head rotation: center -> right -> center -> left -> center
  moveServoSmooth(rothead, currentRothead, ROTHEAD_CENTER, SPEED_ROTHEAD);
  delay(PAUSE);

  moveServoSmooth(rothead, currentRothead, ROTHEAD_RIGHT, SPEED_ROTHEAD);
  delay(PAUSE);

  moveServoSmooth(rothead, currentRothead, ROTHEAD_CENTER, SPEED_ROTHEAD);
  delay(PAUSE);

  moveServoSmooth(rothead, currentRothead, ROTHEAD_LEFT, SPEED_ROTHEAD);
  delay(PAUSE);

  moveServoSmooth(rothead, currentRothead, ROTHEAD_CENTER, SPEED_ROTHEAD);
  delay(PAUSE);

  // Jaw: simulate simple speech
  talkJaw();
  delay(PAUSE);

  // Horizontal eyes: center -> right -> left -> center
  moveServoSmooth(eyesX, currentEyesX, EYES_X_CENTER, SPEED_EYES);
  delay(PAUSE);

  moveServoSmooth(eyesX, currentEyesX, EYES_X_RIGHT, SPEED_EYES);
  delay(PAUSE);

  moveServoSmooth(eyesX, currentEyesX, EYES_X_LEFT, SPEED_EYES);
  delay(PAUSE);

  moveServoSmooth(eyesX, currentEyesX, EYES_X_CENTER, SPEED_EYES);
  delay(PAUSE);

  // Vertical eyes: center -> up -> down -> center
  moveServoSmooth(eyesY, currentEyesY, EYES_Y_CENTER, SPEED_EYES);
  delay(PAUSE);

  moveServoSmooth(eyesY, currentEyesY, EYES_Y_UP, SPEED_EYES);
  delay(PAUSE);

  moveServoSmooth(eyesY, currentEyesY, EYES_Y_DOWN, SPEED_EYES);
  delay(PAUSE);

  moveServoSmooth(eyesY, currentEyesY, EYES_Y_CENTER, SPEED_EYES);
  delay(PAUSE);
}
