#include <ControlMsg.h>

const int gate_toggle_pin = 3;
const int stricker_button_pin = 4;
const int pitch_angle_pin = A3;
const int picker_angle_pin = A2;
const int hc05_enable_pin = 2;

const int stick_x_pin = A1;
const int stick_y_pin = A0;

const byte pitch_angle_position_count = 16;

byte readSubdividedPitchAngle() {
    const int position_index = ((long)analogRead(pitch_angle_pin) * (pitch_angle_position_count - 1) + 511) / 1023;
    const int pitch_angle = CONTROL_MSG_PITCH_ANGLE_MIN +
        (long)position_index * (CONTROL_MSG_PITCH_ANGLE_MAX - CONTROL_MSG_PITCH_ANGLE_MIN) /
        (pitch_angle_position_count - 1);

    return (byte)constrain(pitch_angle, CONTROL_MSG_PITCH_ANGLE_MIN, CONTROL_MSG_PITCH_ANGLE_MAX);
}

void setup() {
    pinMode(gate_toggle_pin, INPUT);
    pinMode(stricker_button_pin, INPUT);
    pinMode(pitch_angle_pin, INPUT);
    pinMode(picker_angle_pin, INPUT);

    pinMode(hc05_enable_pin, OUTPUT);

    digitalWrite(hc05_enable_pin, LOW);

    Serial.begin(9600);
}

void loop() {
    byte control_byte = 0x00;

    if(digitalRead(gate_toggle_pin) == HIGH) {
        control_byte |= CONTROL_MSG_GATE_TOGGLE;
    }

    if(digitalRead(stricker_button_pin) == HIGH) {
        control_byte |= CONTROL_MSG_GATE_STRICKER;
    }

    byte pitch_angle = readSubdividedPitchAngle();

    byte picker_angle = (1023 - (long)analogRead(picker_angle_pin)) * 180 / 1023;
    picker_angle = constrain(picker_angle, CONTROL_MSG_PICKER_ANGLE_MIN, CONTROL_MSG_PICKER_ANGLE_MAX);

    uint16_t stickX = analogRead(stick_x_pin);
    uint16_t stickY = analogRead(stick_y_pin);

    ControlPacket packet = { control_byte, pitch_angle, picker_angle, stickX, stickY, 0x00 };
    updateControlPacketChecksum(packet);

    Serial.write(CONTROL_MSG_START_BYTE);
    Serial.write((byte*)&packet, sizeof(ControlPacket));

    delay(100);
}
