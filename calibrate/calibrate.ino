#include <Servo.h>

Servo servo;
const int SERVO_PIN = 9;
const int BUTTON_PIN = 2;

void setup() {
  Serial.begin(9600);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  Serial.println("** KRAB-E SERVO CALIBRATION **");
  Serial.println("1. Connect servo to male connector");
  Serial.println("2. Press button to calibrate.");
  Serial.println("");
}

void loop() {
  // check if button is pressed
  if (digitalRead(BUTTON_PIN) == LOW) {
    Serial.println("Calibrating servo");
    servo.attach(SERVO_PIN);
    servo.write(90);
    Serial.println("Servo has been centered to 90 degrees.");
    delay(1000);
    servo.detach();
    Serial.println("Calibration complete. Servo is now safe to unplug.");
    Serial.println("Ready for next servo.");
    delay(500);
  }
}
