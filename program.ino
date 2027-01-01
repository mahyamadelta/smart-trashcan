#include <ESP32Servo.h>

const int trigPin = 17;
const int echoPin = 18;
const int servoPin = 13; 
Servo myServo;

void setup() {
  Serial.begin(115200);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  ESP32PWM::allocateTimer(0);
  myServo.setPeriodHertz(50);
  myServo.attach(servoPin, 500, 2400);
  myServo.write(0);
}

void loop() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long durasi = pulseIn(echoPin, HIGH, 30000);
  float jarak = (durasi > 0) ? (durasi * 0.0343f / 2.0f) : -1.0f;

  Serial.print("Jarak (cm): ");
  Serial.println(jarak);

  if (jarak > 0 && jarak < 20.0f) {
    myServo.write(90);
    delay(2000);
  } else {
    myServo.write(0);
  }

  delay(100);
}
