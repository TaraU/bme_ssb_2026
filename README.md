# BME Summer Springboard 2026

Materials for the Biomedical Engineering Summer Springboard course: the per-student robotic **finger** build (Day 5) and the team robotic **hand** build (Days 6–8).

## Arduino sketches

Each sketch lives in its own folder (the Arduino IDE requires the `.ino` to sit inside a folder of the same name). Open the `.ino` to load it. All sketches use the built-in **Servo** library and an **Arduino Uno**.

### Setup and testing

**`2026_05_17--servo_curl`**
Curls one servo back and forth, 0° → 180° → 0° on a loop. A quick test of a single finger's motion after stringing. Servo signal on **pin 9**, no sensor needed.

**`2026_05_24--servo_open_hold`**
Drives one servo to a set angle and **holds it there**, so you can mount a pulley at the exact "open" position without it drifting. Set `OPEN_ANGLE` and `SIGNAL_PIN` before uploading; work one servo at a time. Open angles: thumb / index / ring = **0°**, middle / little = **180°** (those two mount inverted).

**`2026_05_25--hand_curl_one_at_a_time`**
Tests the fully assembled hand: curls each finger **open → closed → open, one at a time**, with a pause between each. Servo pins: thumb 3, index 5, middle 6, ring 9, little 10. Start with `TEST_FRACTION = 0.5` for a gentle half-travel run, then raise to `1.0`.

### Flex sensors: reading and control

**`2026_05_17--flex_read`**
Reads one flex sensor and prints the value to the Serial Monitor (9600). Use it to find a finger's **flat** and **fully bent** values for calibration. Sensor divider on **A0**.

**`2026_05_17--flex_to_servo`**
One flex sensor drives one servo: the finger follows your bend in real time. Set `FLEX_FLAT` / `FLEX_BENT` from the flex-read values. This is the **finger** control sketch.

**`2026_06_20--flex5_serial_plotter`**
Reads all five flex sensors as labeled traces in the Serial Plotter (115200). Use it to wire-check the glove and read each finger's flat/bent values.

**`2026_06_20--glove_mirror`**
Five flex sensors drive the five hand servos: the hand **mirrors** your gloved hand. Set each finger's flat/bent values. This is the **hand** control sketch.
