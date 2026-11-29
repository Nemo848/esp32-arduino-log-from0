int myNumb;
int buzzPin = 13;
String msg = "Please Input Your Number :)";

void setup() {
  Serial.begin(9600);
  pinMode(buzzPin, OUTPUT);
  delay(1000);
  Serial.println(msg);
}

void loop() {
  while (Serial.available() == 0) {
  }

  myNumb = Serial.parseInt();
  while (Serial.available() > 0) Serial.read(); 

  Serial.print("You entered: ");
  Serial.println(myNumb);

  if (myNumb > 10) {
    Serial.println("Oh no, take cover!!");
    digitalWrite(buzzPin, HIGH);
    delay(2000);
    digitalWrite(buzzPin, LOW);
  } else {
    Serial.println("You're safe...");
  }

  Serial.println(msg);
}
