const int speed = 150; //movement speed (MAX: 255)
const int metal_sensor = 10; //metal detector
const int encoderPin = 2; //encoder

const int SLOTS = 20;             // 20 slots + 20 teeth = 40 transitions per revolution
const float CIRCUMFERENCE_CM = 21.3; //wheel circumference
const float CM_PER_TICK = 0.8935; //ditance per tick

volatile long ticks = 0;
volatile unsigned long lastTickTime = 0;

// Separate distance and displacement tracking
float displacement = 0.0;   // net position (forward - backward) for mapping
float totalDistance = 0.0;  // total distance covered regardless of direction

long lastSnapTicks = 0;     // to calculate tick difference each interval
int direction = 0;          // 1 = forward, -1 = backward, 0 = stopped

unsigned long lastReportTime = 0;
const unsigned long REPORT_INTERVAL = 500;

void setup() {
  pinMode(5, OUTPUT);
  pinMode(7, OUTPUT);
  pinMode(8, OUTPUT);
  pinMode(9, OUTPUT);
  pinMode(11, OUTPUT);
  pinMode(12, OUTPUT);
  pinMode(13, OUTPUT);
  pinMode(metal_sensor, INPUT);
  pinMode(encoderPin, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(encoderPin), countTick, RISING);

  Serial.begin(9600);
  Serial.println("start");
  Serial.println("time_ms, ticks, displacement_cm, total_distance_cm");

  digitalWrite(8, LOW);
  digitalWrite(7, LOW);
  analogWrite(9, 0);
  digitalWrite(12, LOW);
  digitalWrite(13, LOW);
  digitalWrite(5, LOW);
  analogWrite(11, 0);
}

void loop() {
  Move();

  if (MetalDetect()) {
    Serial.println("METAL DETECTED");
    BuzzerOn();
    delay(10);
    BuzzerOff();
  }

  unsigned long now = millis();
  if (now - lastReportTime >= REPORT_INTERVAL) {
    lastReportTime = now;

    noInterrupts();
    long snapTicks = ticks;
    interrupts();

    // How many ticks happened since last report
    long deltaTicks = snapTicks - lastSnapTicks;
    lastSnapTicks = snapTicks;

    float deltaCM = deltaTicks * CM_PER_TICK;

    // only accumilate ticks when actually moving
   if (direction != 0 && deltaTicks > 0) {
      float deltaCM = deltaTicks * CM_PER_TICK;
      totalDistance += deltaCM;
      displacement += deltaCM * direction;
    }

    Serial.print("Time (ms):");
    Serial.print(now);
    Serial.print(", ");
    Serial.print("Ticks:");
    Serial.print(snapTicks);
    Serial.print(", ");
    Serial.print("Displacement (cm):");
    Serial.print(displacement, 2);
    Serial.print(", ");
    Serial.print("Total Distance (cm):");
    Serial.println(totalDistance, 2);
  }
}

void countTick() {
  unsigned long now = micros();
  if (now - lastTickTime > 4000) {  // minimum 8ms between ticks
    ticks++;
    lastTickTime = now;
  }
}

void resetOdometry() {
  noInterrupts();
  ticks = 0;
  interrupts();
  displacement = 0;
  totalDistance = 0;
  lastSnapTicks = 0;
  direction = 1;
  Serial.println("Odometry reset");
  Serial.println("time_ms, ticks, displacement_cm, total_distance_cm");
}

void Move() {
  if (Serial.available() > 0) {
    char c = Serial.read();

    if (c == 'F') {
      direction = 1;
      delay(100);
      digitalWrite(7, HIGH);
      digitalWrite(8, LOW);
      
      digitalWrite(12, HIGH);
      digitalWrite(13, LOW);

      analogWrite(9, 255);
      delay(50);
      analogWrite(9, speed);
      analogWrite(11, speed);
      Serial.println("Forward");

    } else if (c == 'S') {
      direction = 0;
      digitalWrite(7, LOW);
      digitalWrite(8, LOW);
      analogWrite(9, 0);
      digitalWrite(12, LOW);
      digitalWrite(13, LOW);
      analogWrite(11, 0);
      Serial.println("Stopped");

    } else if (c == 'B') {
      direction = -1;
      delay(100);
      digitalWrite(7, LOW);
      digitalWrite(8, HIGH);

      digitalWrite(12, LOW);
      digitalWrite(13, HIGH);

      analogWrite(11, 255);
      delay(50);
      analogWrite(9, speed);
      analogWrite(11, speed);
      Serial.println("Backward");

    } else if (c == 'R') {
      resetOdometry();
    }
  }
}

bool MetalDetect() {
  if (digitalRead(metal_sensor) == LOW) {
    delay(50);
    return digitalRead(metal_sensor) == LOW;
  }
  return false;
}

void BuzzerOn() {
digitalWrite (5, HIGH);
}

void BuzzerOff() {
  digitalWrite(5, LOW);
}