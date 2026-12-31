// Sonar radar - Elegoo Mega 2560
// Adapted from How To Mechatronics' Arduino Radar Project
// Wiring: Trig -> pin 2, Echo -> pin 9, servo orange -> pin 12, buzzer + -> pin 8

#include <Servo.h>

const int trigPin = 2;    // sensor Trig
const int echoPin = 9;    // sensor Echo
const int servoPin = 12;  // servo orange (signal) wire
const int buzzerPin = 8;  // buzzer + (long leg)

// Sweep range in degrees. Wider = more movement.
const int minAngle = 5;
const int maxAngle = 175;

// Buzzer: beeps when something is closer than this, faster the closer it gets
const int alertDistance = 30;   // cm
const int beepTone = 2000;      // pitch in Hz

long duration;
int distance;
int beepCounter = 0;
Servo myServo;

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(buzzerPin, OUTPUT);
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

// Move to one angle, measure, beep if needed, send the reading to Processing
void scanAt(int angle) {
  myServo.write(angle);
  delay(30);
  distance = calculateDistance();
  updateBuzzer(distance);
  Serial.print(angle);
  Serial.print(",");
  Serial.print(distance);
  Serial.print(".");
}

// Parking-sensor style: the closer the object, the faster the beeps
void updateBuzzer(int d) {
  if (d >= alertDistance) {        // nothing close: stay quiet
    noTone(buzzerPin);
    beepCounter = 0;
    return;
  }
  // very close = beep every step (solid tone); near the limit = beep every 6th step
  int period = map(d, 2, alertDistance, 1, 6);
  period = constrain(period, 1, 6);
  beepCounter++;
  if (beepCounter % period == 0) {
    tone(buzzerPin, beepTone);
  } else {
    noTone(buzzerPin);
  }
}

int calculateDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);   // 10 microsecond pulse fires the sensor
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // wait up to 30 ms for the echo (stops the sweep stalling when nothing echoes back)
  duration = pulseIn(echoPin, HIGH, 30000);
  if (duration == 0) {
    return 400;                  // no echo = treat as "nothing in range"
  }
  // speed of sound = 0.034 cm per microsecond; divide by 2 for there-and-back
  return duration * 0.034 / 2;
}
