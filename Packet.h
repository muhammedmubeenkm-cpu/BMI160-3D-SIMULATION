#ifndef PACKET_H
#define PACKET_H

#include <Arduino.h>

struct __attribute__((packed)) IMUPacket
{
    uint8_t header1;
    uint8_t header2;

    float qw;
    float qx;
    float qy;
    float qz;

    uint16_t crc;
};

uint16_t crc16(uint8_t *data, uint16_t length);

#endif