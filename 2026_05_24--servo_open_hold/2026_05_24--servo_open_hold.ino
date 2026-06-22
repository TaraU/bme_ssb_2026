// Servo "open" position hold — for pulley mounting on the Reivax/Kinetix per-team hand.
//
// Drives one MG90S servo to its open angle and holds it indefinitely. Use one servo at a
// time on the testbed: set OPEN_ANGLE for the finger you're mounting, upload, mount and
// screw the pulley while held, cut power, move on to the next finger.
//
// Right-hand open angles (from Reivax ESP32 source: kinetix/firmware/esp32/include/Hand.h:50–66
// applied in calibration mode at Hand.cpp:23–29):
//   Thumb  (1) = 0
//   Index  (2) = 0
//   Middle (3) = 180   (inverted — opposite endpoint)
//   Ring   (4) = 0
//   Little (5) = 180   (inverted — opposite endpoint)

#include <Servo.h>

const int OPEN_ANGLE = 0;   // edit per servo before upload
const int SIGNAL_PIN = 9;   // Arduino digital pin driving the servo's signal wire

Servo s;

void setup() {
  s.attach(SIGNAL_PIN);
  s.write(OPEN_ANGLE);
}

void loop() {
  // hold position indefinitely
}
