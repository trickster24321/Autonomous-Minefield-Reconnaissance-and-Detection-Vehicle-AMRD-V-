int ledpin = 13;
int state = 0;
int flag =0;

void setup() {
  // put your setup code here, to run once:
pinMode(ledpin, OUTPUT);
digitalWrite(ledpin, LOW);
Serial.begin(9600);
}

void loop() {
  if(Serial.available()>0) {
    state = Serial.read();
    char c = Serial.read();
    flag = 0;
    Serial.println(c);
    Serial.println("output recieved");
  }

  }
  // put your main code here, to run repeatedly:

}
