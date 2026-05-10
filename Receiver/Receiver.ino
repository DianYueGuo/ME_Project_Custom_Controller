#include <Servo.h>

Servo gateServo;

void setup() {
    Serial.begin(9600);

    pinMode(A0, OUTPUT);
    digitalWrite(A0, LOW);

    gateServo.attach(12);
}

void loop() {
    if (Serial.available() > 0) {
        int read = Serial.read();

        if (read == 1) {
            gateServo.write(45);
        }

        if (read == 0) {
            gateServo.write(80);
        }
    }
}
