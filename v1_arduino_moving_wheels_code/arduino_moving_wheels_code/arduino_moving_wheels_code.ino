void setup() {
  // put your setup code here, to run once:
  pinMode(7, OUTPUT);  
  pinMode(8, OUTPUT);
  pinMode(9, OUTPUT);
  pinMode(11, OUTPUT);
  pinMode(12, OUTPUT);
  pinMode(13, OUTPUT);
  pinMode(10, INPUT);
  pinMode(2, INPUT);

  digitalWrite(8, LOW);
  digitalWrite(7, LOW);
  digitalWrite(9, 0);
  digitalWrite(12, LOW);
  digitalWrite(13, LOW);
  digitalWrite(11, 0);

  Serial.begin(9600);
}

void loop() {
  // put your main code here, to run repeatedly:
  if(Serial.available()>0) {  
    char c = Serial.read();

    if ( c == 'F') {
      digitalWrite(7, HIGH);
  digitalWrite(8, LOW);
  analogWrite(9, 100);
    Serial.println("output recieved");
    } else if (c == 'S') {
      digitalWrite(7, LOW);
      digitalWrite(8, LOW);
      analogWrite(9, 0);
      Serial.println("Stopped");
    }
}
}
