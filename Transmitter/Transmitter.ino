#include <ControlMsg.h>

const int gate_toggle_pin = 3;
const int stricker_button_pin = 4;
const int hc05_enable_pin = 2;

void setup() {
    pinMode(gate_toggle_pin, INPUT);
    pinMode(stricker_button_pin, INPUT);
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

    ControlPacket packet = { control_byte };

    Serial.write((byte*)&packet, sizeof(ControlPacket));

    delay(100);
}
