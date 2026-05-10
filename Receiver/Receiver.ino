#include <Servo.h>
#include <ControlMsg.h>

const int gate_servo_pin = 12;
const int stricker_servo_pin = 3;
const int hc05_enable_pin = A0;

Servo gateServo;

const int gate_servo_down_angle = 40;
const int gate_servo_back_angle = 80;

Servo strickerServo;

const int stricker_servo_neutral_angle = 90;
const int stricker_servo_strike_angle = 0;

void setup() {
    Serial.begin(9600);

    pinMode(hc05_enable_pin, OUTPUT);
    digitalWrite(hc05_enable_pin, LOW);

    gateServo.attach(gate_servo_pin);
    strickerServo.attach(stricker_servo_pin);
}

void loop() {
    if (Serial.available() > 0) {
        int read = Serial.read();
        byte read_byte = (byte)read;

        if (read_byte & CONTROL_MSG_GATE_TOGGLE) {
            gateServo.write(gate_servo_down_angle);
        } else {
            gateServo.write(gate_servo_back_angle);
        }

        if (read_byte & CONTROL_MSG_GATE_STRICKER) {
            strickerServo.write(stricker_servo_strike_angle);
        } else {
            strickerServo.write(stricker_servo_neutral_angle);
        }
    }
}
