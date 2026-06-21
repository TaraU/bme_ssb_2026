/*
 * 2026_06_20--flex5_serial_plotter.ino
 *
 * Reads all 5 glove flex sensors and streams them to the Arduino Serial Plotter
 * as 5 labeled traces (Thumb / Index / Middle / Ring / Little).
 *
 * Use it to:
 *   - confirm every sensor is wired and alive (each trace should move when you
 *     bend THAT finger, and only that finger)
 *   - read off the FLAT value and the full-BENT value for each finger, which go
 *     into FLEX_FLAT[] / FLEX_BENT[] in the gesture sketch
 *
 * HOW TO VIEW:
 *   Tools > Serial Plotter, then set the baud dropdown (bottom-right) to 115200
 *   to match Serial.begin below. (115200, not 9600 - five channels need the
 *   faster rate or the plot lags behind.)
 *
 * WIRING (per finger): flex sensor + 22k divider
 *   - flex sensor: one leg -> 5V, other leg -> the junction node
 *   - 22k resistor: junction -> GND
 *   - junction -> the analog pin below
 *   Power the dividers from the Arduino's own 5V/GND, and keep a common ground.
 *
 * PIN MAP (matches the hand sketches):
 *   A0 Thumb   A1 Index   A2 Middle   A3 Ring   A4 Little
 */

const int   FLEX_PIN[5] = {A0, A1, A2, A3, A4};
const char *NAMES[5]    = {"Thumb", "Index", "Middle", "Ring", "Little"};

// Light averaging to calm the jitter. Set to 1 if you want raw readings.
const int SAMPLES = 4;

// Milliseconds between plotted points. Higher = slower, calmer scroll.
const int PLOT_DELAY_MS = 30;

void setup() {
  Serial.begin(115200);
}

void loop() {
  for (int i = 0; i < 5; i++) {
    // Throwaway read: lets the ADC settle onto this channel before we trust it.
    // The 22k divider is a bit high-impedance, so without this the previous
    // finger's value can "bleed" into this one.
    analogRead(FLEX_PIN[i]);

    long acc = 0;
    for (int s = 0; s < SAMPLES; s++) acc += analogRead(FLEX_PIN[i]);
    int value = acc / SAMPLES;

    // "Name:value" + tab gives the plotter a labeled trace with a legend.
    Serial.print(NAMES[i]);
    Serial.print(':');
    Serial.print(value);
    if (i < 4) Serial.print('\t');
  }
  Serial.println();          // newline = one complete sample across all 5
  delay(PLOT_DELAY_MS);
}
