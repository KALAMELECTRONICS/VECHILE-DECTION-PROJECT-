#define trigPin 11
#define echoPin 10
#define enA 3
#define in1 5
#define in2 6
#define buzzerPin 12

long duration;
int distance;

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(enA, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
  Serial.begin(9600);
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  analogWrite(enA, 100);
}

void loop() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  duration = pulseIn(echoPin, HIGH);
  distance = duration * 0.034 / 2;
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  if (distance > 30) {
    analogWrite(enA, 180);
    noTone(buzzerPin);
  }
  else if (distance > 10 && distance <= 30) {
    int speed = map(distance, 30, 10, 180, 60);
    analogWrite(enA, speed);
    noTone(buzzerPin);
  }
  else if (distance > 2 && distance <= 10) {
    int speed = map(distance, 10, 2, 60, 30);
    analogWrite(enA, speed);
    int delayTime = map(distance, 10, 2, 300, 50);
    digitalWrite(buzzerPin, HIGH);
    delay(delayTime);
    digitalWrite(buzzerPin, LOW);
    delay(delayTime);
  }
  else if (distance <= 2) {
    analogWrite(enA, 0);
    digitalWrite(buzzerPin, HIGH);
    delay(5000);
    digitalWrite(buzzerPin, LOW);
    analogWrite(enA, 100);
  }

  delay(50);
}
