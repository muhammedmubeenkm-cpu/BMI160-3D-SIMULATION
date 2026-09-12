#include "Packet.h"

uint16_t crc16(uint8_t *data, uint16_t length)
{
    uint16_t crc = 0xFFFF;

    while(length--)
    {
        crc ^= *data++;

        for(uint8_t i=0;i<8;i++)
        {
            if(crc & 1)
                crc = (crc >> 1) ^ 0xA001;
            else
                crc >>=1;
        }
    }

    return crc;
}