#ifndef CONTROL_MSG_H
#define CONTROL_MSG_H

#include <Arduino.h>

#define CONTROL_MSG_GATE_TOGGLE 0x01
#define CONTROL_MSG_GATE_STRICKER 0x02
#define CONTROL_MSG_START_BYTE 0xA5

struct __attribute__((packed)) ControlPacket {
    uint8_t binary_states;
    uint8_t pitch_angle;
    uint8_t picker_angle;
    uint16_t stickX;
    uint16_t stickY;
    uint8_t checksum;
};

inline uint8_t calculateControlPacketChecksum(const ControlPacket& packet) {
    const uint8_t* packetBytes = (const uint8_t*)&packet;
    uint8_t checksum = 0;

    for (size_t i = 0; i < sizeof(ControlPacket) - sizeof(packet.checksum); i++) {
        checksum += packetBytes[i];
    }

    return checksum;
}

inline void updateControlPacketChecksum(ControlPacket& packet) {
    packet.checksum = calculateControlPacketChecksum(packet);
}

inline bool isControlPacketChecksumValid(const ControlPacket& packet) {
    return packet.checksum == calculateControlPacketChecksum(packet);
}

#endif // CONTROL_MSG_H
