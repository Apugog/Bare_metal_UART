#include <stdint.h>
#include "led.h"
#include "uart.h"

void USART2_IRQHandler(void)
{
	if( USART2_SR & USART_SR_RXNE)
	{
		// Blocking read: wait for incoming character from terminal
		uint8_t ch = uart_read_char();

		// Echo the character back to terminal
		uart_write_char(ch);
	}
}

int main(void)
{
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
	}

	return 0;
}

