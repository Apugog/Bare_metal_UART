#include <stdint.h>
#include <stdbool.h>
#include "led.h"
#include "uart.h"
#include "ping_pong_buffer.h"
#include "cmd_parser.h"

pingpong_buf_t pp;

void USART2_IRQHandler(void)
{
	if( USART2_SR & USART_SR_RXNE)
	{
		uint8_t ch = (uint8_t)(USART2_DR & 0xFF);
		uart_write_char(ch);
		pingpong_put_char(&pp, ch);
	}
}

int main(void)
{
	pingpong_init(&pp);
	led_init_all();
	uart_init();
	uart_write_string("\r\n--- Bare-Metal STM32 UART CLI Ready ---\r\n");
	uart_write_string("Type 'help' to list commands.\r\n> ");

	char *frame = NULL;
	uint32_t len = 0;

	while(1)
	{
		if (pingpong_get_frame(&pp, &frame, &len))
		{
			cmd_status_t err = cmd_parser_execute(frame);
			switch(err){
				case CMD_ERR_UNKOWN: 
						uart_write_string("\r\nERR: unknown command");
						uart_write_string(". Type 'help' for options.\r\n");
						break;
				case CMD_ERR_INVALID_ARGS: 
						uart_write_string("\r\nERR: invalid argument\r\n");
						break;
				case CMD_SUCCESS:
						break;
			}
			uart_write_string("> ");
		}

	}

	return 0;
}

