#include <stdint.h>
#include <stdbool.h>
#include "led.h"
#include "uart.h"
#include "ping_pong_buffer.h"

pingpong_buf_t pp;

void USART2_IRQHandler(void)
{
	if( USART2_SR & USART_SR_RXNE)
	{
		uint8_t ch = (uint8_t)(USART2_DR & 0xFF);
		pingpong_put_char(&pp, ch);
	}
}

int main(void)
{
	pingpong_init(&pp);
	led_init_all();
	uart_init();
	uart_write_string("\r\n--- STM32F407 Bare-Metal UART Initialized ---\r\n");
	uart_write_string("Type any character to echo back:\r\n");

	char *frame = NULL;
	uint32_t len = 0;

	while(1)
	{
		led_on(LED_GREEN);

		delay(DELAY_COUNT_1S);

	    led_off(LED_GREEN);
		
		delay(DELAY_COUNT_1S);

		if (pingpong_get_frame(&pp, &frame, &len))
		{
			uart_write_string("\r\n[FRAME RECEIVED]: ");
			uart_write_string(frame);
			uart_write_string("\r\n");
		}

	}

	return 0;
}

