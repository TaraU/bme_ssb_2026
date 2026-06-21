/*
 * 2026_05_25--hand_curl_one_at_a_time.ino
 *
 * First end-to-end test of the assembled Reivax hand.
 * Curls each finger from MAX_OPEN to MAX_CLOSED and back, ONE AT A TIME,
 * with a pause between fingers so you can stop the program if anything
 * looks wrong before the next finger moves.
 *
 * Source for open/closed angles:
 *   source_material/reivax_hand_stls/kinetix/firmware/esp32/include/Hand.h:50-66
 *   (right-hand branch — the #else clause of #ifdef LEFT_HAND)
 *
 * C++ naming gotcha from Hand.h:
 *   THUMB_*   = thumb           (wiki finger 1)
 *   FINGER1_* = index           (wiki finger 2)
 *   FINGER2_* = middle          (wiki finger 3)   *INVERTED in mounting
 *   FINGER3_* = ring            (wiki finger 4)
 *   FINGER4_* = little/pinky    (wiki finger 5)   *INVERTED in mounting
 *
 * Wiring:
 *   - Facmogu 5V/4A PSU → barrel jack → red(+) + blue(-) breadboard rails
 *   - Each servo: red→V+ rail, brown→V- rail, yellow→Arduino digital pin below
 *   - Arduino GND jumper → V- rail (shared ground reference, critical)
 *   - Arduino powered separately via USB
 *
 * Safety note for first run:
 *   TEST_FRACTION is set to 0.5 by default — each finger only goes HALFWAY
 *   between MAX_OPEN and MAX_CLOSED. This reveals tendon tension issues with
 *   much less stress than a full-travel sweep. Once you've seen half-travel
 *   work cleanly, bump TEST_FRACTION to 1.0 for the real range.
 */

#include <Servo.h>

// ---------- Pin assignment ----------
// Any 5 digital pins work — Servo library doesn't need PWM-capable pins.
// Pins 3/5/6/9/10 are conventional and physically clean on the breadboard.
const int THUMB_PIN  = 3;
const int INDEX_PIN  = 5;
const int MIDDLE_PIN = 6;
const int RING_PIN   = 9;
const int LITTLE_PIN = 10;

// ---------- Runtime open/closed angles (right hand, from Hand.h) ----------
const int THUMB_OPEN  = 30,  THUMB_CLOSED  = 180; // THUMB_*  in Hand.h
const int INDEX_OPEN  = 10,  INDEX_CLOSED  = 180; // FINGER1_* in Hand.h
const int MIDDLE_OPEN = 180, MIDDLE_CLOSED = 0;   // FINGER2_* (inverted)
const int RING_OPEN   = 0,   RING_CLOSED   = 180; // FINGER3_*
const int LITTLE_OPEN = 180, LITTLE_CLOSED = 35;  // FINGER4_* (inverted)

// ---------- Test parameters ----------
const float TEST_FRACTION = 1;     // 0.5 = halfway closed; bump to 1.0 after a clean half-travel run
const int   SWEEP_DELAY_MS  = 20;    // ms per 1° step (lower = faster sweep; 20 ms ≈ 50°/sec)
const int   HOLD_OPEN_MS    = 1500;  // pause at open before sweeping closed
const int   HOLD_CLOSED_MS  = 1000;  // pause at closed before sweeping open
const int   BETWEEN_FINGERS_MS = 3000; // pause between fingers (time to inspect / stop program)

// ---------- Servos ----------
Servo thumbServo, indexServo, middleServo, ringServo, littleServo;

void slowSweep(Servo &s, int from, int to) {
  int step = (from < to) ? 1 : -1;
  for (int a = from; a != to; a += step) {
    s.write(a);
    delay(SWEEP_DELAY_MS);
  }
  s.write(to);
}

int partialClose(int openAngle, int closedAngle) {
  // Linear interpolate between open and closed by TEST_FRACTION.
  // Works correctly for both directions (e.g., 0→180 and 180→0).
  return openAngle + (int)((closedAngle - openAngle) * TEST_FRACTION);
}

void curlOnce(const char *name, Servo &s, int openAngle, int closedAngle) {
  int target = partialClose(openAngle, closedAngle);
  Serial.print(name);
  Serial.print(": open=");   Serial.print(openAngle);
  Serial.print("  closing→"); Serial.print(target);
  Serial.print("  (full closed would be "); Serial.print(closedAngle); Serial.println(")");

  s.write(openAngle);
  delay(HOLD_OPEN_MS);

  slowSweep(s, openAngle, target);
  delay(HOLD_CLOSED_MS);

  slowSweep(s, target, openAngle);
  delay(HOLD_OPEN_MS);

  Serial.print(name); Serial.println(": done");
  delay(BETWEEN_FINGERS_MS);
}

void parkFinger(const char *name, Servo &s, int pin, int openAngle) {
  Serial.print("Parking "); Serial.print(name);
  Serial.print(" on pin "); Serial.print(pin);
  Serial.print(" at open="); Serial.println(openAngle);
  s.attach(pin);
  s.write(openAngle);
  delay(1500); // give the servo time to reach in case the tendon is tight
}

void setup() {
  Serial.begin(9600);
  Serial.println();
  Serial.println("=== Hand curl test — one finger at a time ===");
  Serial.print("TEST_FRACTION = "); Serial.println(TEST_FRACTION);
  Serial.println("Parking each finger at MAX_OPEN before sweep cycle...");

  // Attach + park one finger at a time so any problem is isolated to one servo.
  parkFinger("Thumb",  thumbServo,  THUMB_PIN,  THUMB_OPEN);
  parkFinger("Index",  indexServo,  INDEX_PIN,  INDEX_OPEN);
  parkFinger("Middle", middleServo, MIDDLE_PIN, MIDDLE_OPEN);
  parkFinger("Ring",   ringServo,   RING_PIN,   RING_OPEN);
  parkFinger("Little", littleServo, LITTLE_PIN, LITTLE_OPEN);

  Serial.println("All fingers parked. Curl cycle starting in 3 seconds...");
  delay(3000);
}

void loop() {
  curlOnce("Thumb",  thumbServo,  THUMB_OPEN,  THUMB_CLOSED);
  curlOnce("Index",  indexServo,  INDEX_OPEN,  INDEX_CLOSED);
  curlOnce("Middle", middleServo, MIDDLE_OPEN, MIDDLE_CLOSED);
  curlOnce("Ring",   ringServo,   RING_OPEN,   RING_CLOSED);
  curlOnce("Little", littleServo, LITTLE_OPEN, LITTLE_CLOSED);

  Serial.println("--- All fingers cycled. Pausing 5s before next pass ---");
  delay(5000);
}
