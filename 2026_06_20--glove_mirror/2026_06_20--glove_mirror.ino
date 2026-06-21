/*
 * 2026_06_20--glove_mirror.ino
 *
 * Quick standalone glove mirror: 5 flex sensors (A0-A4) drive 5 servos
 * (pins 3/5/6/9/10). The hand fingers track your gloved fingers, live.
 *
 * Calibration baked in from today's bench numbers (flat / full-bend).
 * >>> NOTE on MIDDLE: its BENT value (300) is a BARE-bend reading. In the glove
 *     the middle sensor was under-flexing (445 -> only 430). Fix that mount and
 *     re-read it IN the glove, then update FLEX_BENT[2] below.
 *
 * Wiring recap:
 *   - each finger: flex sensor + 22k divider -> its A-pin (dividers off Arduino 5V/GND)
 *   - 5 servos powered from the PSU rails (NOT the Arduino 5V)
 *   - COMMON GROUND between Arduino, the dividers, and the servo PSU
 */

#include <Servo.h>

const int   SERVO_PIN[5] = {3, 5, 6, 9, 10};      // thumb, index, middle, ring, little
const int   FLEX_PIN[5]  = {A0, A1, A2, A3, A4};

// Open / closed servo angles (right hand, Hand.h). Middle + little are inverted
// mounts, already baked in so 0=open .. 1=closed works the same for every finger.
const int OPEN_ANGLE[5]  = { 30,  10, 180,   0, 180};
const int CLOSE_ANGLE[5] = {180, 180,   0, 180,  35};

// Calibration: analogRead with finger FLAT and fully BENT (today's numbers).
int FLEX_FLAT[5] = {452, 437, 445, 464, 428};
int FLEX_BENT[5] = {270, 250, 300, 380, 350};     // [2]=middle is a bare-bend; recalibrate in-glove

const int SMOOTH     = 4;    // averaging to calm jitter (1 = raw)
const int LOOP_DELAY = 15;   // ms per update

Servo servos[5];

int frac2angle(int i, float f) {
  if (f < 0) f = 0;
  if (f > 1) f = 1;
  return OPEN_ANGLE[i] + (int)((CLOSE_ANGLE[i] - OPEN_ANGLE[i]) * f);
}

void setup() {
  Serial.begin(9600);
  Serial.println("Glove mirror — parking fingers open...");
  for (int i = 0; i < 5; i++) {
    servos[i].attach(SERVO_PIN[i]);
    servos[i].write(OPEN_ANGLE[i]);     // park open, one at a time (nothing lurches)
    delay(150);
  }
  delay(600);
  Serial.println("Ready. Flex your gloved fingers to mirror.");
}

void loop() {
  for (int i = 0; i < 5; i++) {
    analogRead(FLEX_PIN[i]);             // settle read (22k divider is high-ish impedance)
    long acc = 0;
    for (int s = 0; s < SMOOTH; s++) acc += analogRead(FLEX_PIN[i]);
    int raw = acc / SMOOTH;

    // flat -> 0 (open), bent -> 1 (closed). Bent reads LOWER, hence flat,bent order.
    long pmil = map(raw, FLEX_FLAT[i], FLEX_BENT[i], 0, 1000);
    float f = constrain(pmil, 0, 1000) / 1000.0;
    servos[i].write(frac2angle(i, f));
  }
  delay(LOOP_DELAY);
}
