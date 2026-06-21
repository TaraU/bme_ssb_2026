#include <Servo.h>

Servo myServo;

const int FLEX_FLAT = 449;
const int FLEX_BENT = 160;

void setup() {
  Serial.begin(9600);
  myServo.attach(9);
}

void loop() {
  int flexValue = analogRead(A0);
  int servoAngle = map(flexValue, FLEX_FLAT, FLEX_BENT, 0, 180);
  servoAngle = constrain(servoAngle, 0, 180);
  myServo.write(servoAngle);

  Serial.print("flex: ");
  Serial.print(flexValue);
  Serial.print(" -> servo: ");
  Serial.println(servoAngle);

  delay(20);
}
