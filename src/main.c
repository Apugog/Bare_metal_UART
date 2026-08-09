#include <stdint.h>
#include "led.h"
#include "uart.h"

int main(void)
{
	led_init_all();
	uart_init();
	uart_write_string("\r\n--- STM32F407 Bare-Metal UART Initialized ---\r\n");
	uart_write_string("Type any character to echo back:\r\n");

	while(1)
	{
            // Blocking read: wait for incoming character from terminal
            uint8_t ch = uart_read_char();
    
            // Visual indicator: toggle LED when character received
            led_on(LED_GREEN);
    
            // Echo the character back to terminal
            uart_write_char(ch);
    
            led_off(LED_GREEN);
	}

	return 0;
}

