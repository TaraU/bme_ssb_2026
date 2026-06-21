# BME Summer Springboard 2026

Materials for the Biomedical Engineering Summer Springboard course: the per-student robotic **finger** build (Day 5) and the team robotic **hand** build (Days 6–8).

## Arduino sketches

Each sketch lives in its own folder (the Arduino IDE requires the `.ino` to sit inside a folder of the same name). Open the `.ino` to load it. All sketches use the built-in **Servo** library and an **Arduino Uno**.

### `2026_05_17--servo_curl`
Curls one servo back and forth, sweeping 0° → 180° → 0° smoothly on a loop. Use it to test a single finger's motion after stringing. Servo signal goes on **pin 9**. No sensor needed.

### `2026_05_24--servo_open_hold`
Drives one servo to a set angle and **holds it there**, so you can mount a pulley at the exact "open" position without the servo drifting. Before uploading, set `OPEN_ANGLE` (the finger's open angle) and `SIGNAL_PIN` (the pin you're using). Work one servo at a time.

Open angles: thumb / index / ring = **0°**, middle / little = **180°** (those two mount inverted).

### `2026_05_25--hand_curl_one_at_a_time`
Tests the fully assembled hand by curling each finger **open → closed → open, one at a time**, with a pause between each so you can stop the program if something looks wrong. Servo pins: thumb 3, index 5, middle 6, ring 9, little 10.

Start with `TEST_FRACTION = 0.5` for a gentle half-travel first run, then raise it to `1.0` for the full range once that looks good.
