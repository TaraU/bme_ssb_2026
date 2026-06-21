#include <Servo.h>      // pulls in Arduino's servo library so we can use the Servo commands below

Servo myServo;          // create a servo object called "myServo" — our handle for controlling the servo

void setup() {          // runs ONCE when the board powers on or resets
  myServo.attach(9);    // tell the servo it's wired to digital pin 9 (the signal/yellow wire)
}

void loop() {           // runs OVER AND OVER, forever, after setup()

  // --- sweep from 0° up to 180° (finger curls closed) ---
  for (int angle = 0; angle <= 180; angle++) {  // count up: 0, 1, 2 ... 180
    myServo.write(angle);   // command the servo to move to this angle
    delay(15);              // wait 15 ms so the motion is smooth, not instant
  }
  delay(500);               // pause half a second at the top (fully curled)

  // --- sweep back from 180° down to 0° (finger opens) ---
