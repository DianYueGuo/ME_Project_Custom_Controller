#ifndef CONTROL_MSG_H
#define CONTROL_MSG_H

#define CONTROL_MSG_GATE_TOGGLE 0x01
#define CONTROL_MSG_GATE_STRICKER 0x02

struct ControlPacket {
    uint8_t binary_states;
    uint8_t pitch_angle;
    uint8_t picker_angle;
    uint16_t stickX;
    uint16_t stickY;
};

#endif // CONTROL_MSG_H
