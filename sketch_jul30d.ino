#include <Servo.h>

Servo gateServo;

const int trigPin = 10;
const int echoPin = 9;
const int servoPin = 8;

long duration;
int distance;

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  gateServo.attach(servoPin);
  gateServo.write(0);     // Gate closed

  Serial.begin(9600);
}

void loop() {

  // Send ultrasonic pulse
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);

  distance = duration * 0.0343 / 2;

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  if (distance > 0 && distance <= 15) {

    Serial.println("Car Detected");
    gateServo.write(90);      // Open gate
    delay(300);              // Keep gate open for 3 seconds

  } else {

    gateServo.write(0);       // Close gate

  }

  delay(100);
}