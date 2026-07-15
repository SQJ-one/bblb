#ifndef _PACKET_H_
#define _PACKET_H_

#include <stdint.h>

#define PACKET_BUFFER_SIZE 64 
#define PACKET_HEAD_SIZE 4 
#define PACKET_CRC_SIZE 0x02 

typedef __packed struct
{
    uint8_t addr;
    uint8_t function;
    uint16_t len;
    uint8_t data[1];
}packet_t;

typedef packet_t packet_head_t;
#endif