#include <Servo.h>

const int gate_servo_pin = 12;
const int hc05_enable_pin = A0;

Servo gateServo;

void setup() {
    Serial.begin(9600);

    pinMode(hc05_enable_pin, OUTPUT);
    digitalWrite(hc05_enable_pin, LOW);

    gateServo.attach(gate_servo_pin);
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
