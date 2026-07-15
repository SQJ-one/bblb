#include "packet.h"
#include "usart.h"
#include <stdio.h>
#include "packet.h"
#include <stdbool.h>
#include <string.h>

uint8_t packet_buffer[PACKET_BUFFER_SIZE] = {0};
uint32_t recv_packet_size = 0;
int32_t packet_total_size = 0;
UART_HandleTypeDef *pack_huart;

extern volatile bool g_new_packet_ready;
extern uint8_t g_app_rx_buffer[PACKET_BUFFER_SIZE];
extern uint32_t g_app_rx_len;

extern uint16_t calc_crc16(unsigned char *buf, int len);

#define DEBUG

int32_t parse_packet_head(uint8_t *packet_buffer)
{
    packet_head_t *packet = (packet_head_t *)packet_buffer;
    uint16_t data_len = __REV16(packet->len);

#ifdef DEBUG
    printf("addr : 0x%x\r\n", packet->addr);
    printf("function : 0x%x\r\n",packet->function);
    printf("len : 0x%04x\r\n", __REV16(packet->len));
#endif


    if (data_len > PACKET_BUFFER_SIZE - PACKET_HEAD_SIZE - PACKET_CRC_SIZE)
        return -1;
    return __REV16(packet->len);
}


void show_packet(uint8_t *packet_buffer,uint16_t pck_len)
{
    packet_t *packet = (packet_head_t *)packet_buffer;
    for (int i = 0;i < pck_len;i++)
    {
        printf("0x%02x ",packet->data[i]);
    }
}


bool isValidCrc16(uint8_t *packet_buffer)
{
    packet_t *packet = (packet_t *)packet_buffer;
    uint16_t datalen = __REV16(packet->len);
 
    uint16_t calc_crc_value = calc_crc16(packet_buffer,PACKET_HEAD_SIZE + datalen);
    uint16_t pkt_crc_value = 0;

    pkt_crc_value = (packet->data[datalen] << 8)|(packet->data[datalen + 1]);

    return (pkt_crc_value == calc_crc_value)?(true):(false);
}

void process_packet(UART_HandleTypeDef *huart,uint16_t Size)
{
    int32_t datasize = 0;
    recv_packet_size += Size;

    if (!packet_total_size && recv_packet_size >= PACKET_HEAD_SIZE)
    {
        datasize = parse_packet_head(packet_buffer);
        if (datasize < 0)
        {
            printf("packet head error\r\n");
            return;
        }
        packet_total_size = PACKET_HEAD_SIZE + datasize + PACKET_CRC_SIZE;
    }
    if (packet_total_size && recv_packet_size >= packet_total_size)
    {
        show_packet(packet_buffer, datasize);
        bool ok = isValidCrc16(packet_buffer);
				if (ok)
				{
					memset(g_app_rx_buffer, 0, PACKET_BUFFER_SIZE);
					memcpy(g_app_rx_buffer, packet_buffer, packet_total_size);
					g_app_rx_len = packet_total_size;
					g_new_packet_ready = true;
				}
        recv_packet_size = 0;
        packet_total_size = 0;
    }
    init_uart_recv(huart,packet_buffer + recv_packet_size,PACKET_BUFFER_SIZE - recv_packet_size);
    
}