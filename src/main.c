#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "led.h"
#include "uart.h"

#define BUFFER_SIZE 32

typedef struct ring_buff{
	volatile size_t head;
	volatile size_t tail;
	uint8_t ring_buff[BUFFER_SIZE];
	size_t size;
} ring_buff;

ring_buff ring;

void buff_init(ring_buff* ring)
{
	ring->head = 0;
	ring->tail = 0;
	ring->size = BUFFER_SIZE;
}

bool ring_buf_put(ring_buff* ring, uint8_t data){
	if(((ring->head + 1) & (ring->size - 1)) == ring->tail){
		return false;
	}
	ring->ring_buff[ring->head] = data;
	ring->head = (ring->head + 1) & (ring->size - 1);

	return true;
}

bool ring_buf_get(ring_buff* ring, uint8_t *data){
	if(ring->head == ring->tail){
		return false;
	}
	*data = ring->ring_buff[ring->tail];
	ring->tail = (ring->tail + 1) & (ring->size - 1);

	return true;
}


void USART2_IRQHandler(void)
{
	if( USART2_SR & USART_SR_RXNE)
	{
		// Blocking read: wait for incoming character from terminal
		uint8_t ch = (uint8_t)(USART2_DR & 0xFF);
		ring_buf_put(&ring, ch);
	}
}

int main(void)
{
	buff_init(&ring);
	led_init_all();
	uart_init();
	uart_write_string("\r\n--- STM32F407 Bare-Metal UART Initialized ---\r\n");
	uart_write_string("Type any character to echo back:\r\n");

	while(1)
	{
		led_on(LED_GREEN);

		delay(DELAY_COUNT_1S);

	    led_off(LED_GREEN);
		
		delay(DELAY_COUNT_1S);

		uint8_t rx_byte;
		if(ring_buf_get(&ring,&rx_byte)){
			uart_write_char(rx_byte); // Echo received character
		}
	}

	return 0;
}

