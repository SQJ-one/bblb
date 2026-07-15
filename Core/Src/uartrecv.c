#include "usart.h"
#include <stdio.h>
#include "packet.h"

#define RX_BUFFER_SIZE 1024

uint8_t rx_buffer[RX_BUFFER_SIZE] = {0};

extern UART_HandleTypeDef *pack_huart;
extern uint8_t packet_buffer[PACKET_BUFFER_SIZE];
#define DEBUG

void init_uart(UART_HandleTypeDef *huart)
{
#ifdef DEBUG
    printf("Init Uart Idel IT\r\n");
#endif
    pack_huart = huart;
    HAL_UARTEx_ReceiveToIdle_IT(huart,packet_buffer,sizeof(packet_buffer));
}

void init_uart_recv(UART_HandleTypeDef *huart,uint8_t *buffer,uint32_t size)
{
    HAL_UARTEx_ReceiveToIdle_IT(huart,packet_buffer,sizeof(packet_buffer));
}

void uart_interrupt_idle_init(void)
{
    HAL_UARTEx_ReceiveToIdle_IT(&huart1,rx_buffer,sizeof(rx_buffer));
}

extern void process_packet(UART_HandleTypeDef *huart,uint16_t Size);

void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
{
#if 0
    for (int i = 0;i < Size ;i++)
    {
        printf("%c ",rx_buffer[i]);
    }
    printf("\r\n");
    uart_interrupt_idle_init();
#endif
	  process_packet(huart,Size);
}


