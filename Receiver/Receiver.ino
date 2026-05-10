#include <Servo.h>
#include <ControlMsg.h>

const int gate_servo_pin = 12;
const int stricker_servo_pin = 3;
const int pitch_servo_pin = 4;
const int picker_servo_pin = 2;
const int hc05_enable_pin = A0;

Servo gateServo;

const int gate_servo_down_angle = 40;
const int gate_servo_back_angle = 80;

Servo strickerServo;

const int stricker_servo_neutral_angle = 90;
const int stricker_servo_strike_angle = 0;

Servo pitchServo;
Servo pickerServo;

void applyControlPacket(const ControlPacket& packet) {
    byte control_byte = packet.binary_states;

    if (control_byte & CONTROL_MSG_GATE_TOGGLE) {
        gateServo.write(gate_servo_down_angle);
    } else {
        gateServo.write(gate_servo_back_angle);
    }

    if (control_byte & CONTROL_MSG_GATE_STRICKER) {
        strickerServo.write(stricker_servo_strike_angle);
    } else {
        strickerServo.write(stricker_servo_neutral_angle);
    }

    byte pitch_angle = packet.pitch_angle;
    pitchServo.write(pitch_angle);

    byte picker_angle = packet.picker_angle;
    pickerServo.write(picker_angle);
}

void setup() {
    Serial.begin(9600);

    pinMode(hc05_enable_pin, OUTPUT);
    digitalWrite(hc05_enable_pin, LOW);

    gateServo.attach(gate_servo_pin);
    strickerServo.attach(stricker_servo_pin);
    pitchServo.attach(pitch_servo_pin);
    pickerServo.attach(picker_servo_pin);
}

void loop() {
    static ControlPacket packet = { 0x00 };
    static byte packet_index = 0;
    byte* packet_bytes = (byte*)&packet;

    if (Serial.available() > 0) {
        packet_bytes[packet_index] = (byte)Serial.read();
        packet_index++;

        if (packet_index >= sizeof(ControlPacket)) {
            applyControlPacket(packet);
            packet_index = 0;
        }
    }
}
