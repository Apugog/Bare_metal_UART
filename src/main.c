#include <stdint.h>
#include <stdbool.h>
#include "led.h"
#include "uart.h"
#include "ring_buffer.h"

ring_buff_t ring;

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
	ring_buf_init(&ring);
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

