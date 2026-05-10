void setup() {
    pinMode(3, INPUT);
    pinMode(2, OUTPUT);

    digitalWrite(2, LOW);

    Serial.begin(9600);
}

void loop() {
    if(digitalRead(3) == HIGH) {
        Serial.write(1);
    }

    if(digitalRead(3) == LOW) {
        Serial.write(0);
    }

    delay(100);
}
