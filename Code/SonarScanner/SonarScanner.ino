// Sonar Scanner - Elegoo Mega 2560
// Adapted from How To Mechatronics' Arduino Radar Project
// Wiring: Trig -> pin 2, Echo -> pin 9, servo orange -> pin 12

#include <Servo.h>

const int trigPin = 2;    // sensor Trig
const int echoPin = 9;    // sensor Echo
const int servoPin = 12;  // servo orange (signal) wire

// Sweep range in degrees
const int minAngle = 5;
const int maxAngle = 175;

long duration;
int distance;
Servo myServo;

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  Serial.begin(9600);         // must match the Processing sketch
  myServo.attach(servoPin);
}

void loop() {
  // sweep from minAngle up to maxAngle
  for (int i = minAngle; i <= maxAngle; i++) {
    scanAt(i);
  }
  // sweep back from maxAngle down to minAngle
  for (int i = maxAngle; i > minAngle; i--) {
    scanAt(i);
  }
}

// Move to one angle, measure, send the reading to Processing
void scanAt(int angle) {
  myServo.write(angle);
  delay(30);
  distance = calculateDistance();
  Serial.print(angle);
  Serial.print(",");
  Serial.print(distance);
  Serial.print(".");
}

int calculateDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);   // 10 microsecond pulse fires the sensor
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // wait up to 30 ms for the echo
  duration = pulseIn(echoPin, HIGH, 30000);
  if (duration == 0) {
    return 400;                  // no echo = nothing in range
  }
  // speed of sound = 0.034 cm per microsecond; divide by 2 for there and back
  return duration * 0.034 / 2;
}
