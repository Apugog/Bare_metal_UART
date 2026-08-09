#ifndef UART_H
#define UART_H

#include<stdint.h>

#define USART2_BASE 0x40004400U
#define GPIOA_BASE  0x40020000U
#define RCC_BASE    0x40023800U

#define RCC_AHB1ENR (*((volatile uint32_t *)(RCC_BASE + 0x30U)))
#define RCC_APB1ENR (*((volatile uint32_t *)(RCC_BASE + 0x40U)))

#define GPIOA_MODER (*((volatile uint32_t *)(GPIOA_BASE + 0x00U)))
#define GPIOA_PUPDR (*((volatile uint32_t *)(GPIOA_BASE + 0x0CU)))
#define GPIOA_AFRL  (*((volatile uint32_t *)(GPIOA_BASE + 0x20U)))

#define USART2_SR   (*((volatile uint32_t *)(USART2_BASE + 0X00U)))
#define USART2_DR   (*((volatile uint32_t *)(USART2_BASE + 0x04U)))
#define USART2_BRR  (*((volatile uint32_t *)(USART2_BASE + 0x08U)))
#define USART2_CR1  (*((volatile uint32_t *)(USART2_BASE + 0x0CU)))

#define USART_SR_TXE  (1U << 7)
#define USART_SR_RXNE (1U << 5)
#define USART_CR1_UE  (1U << 13)
#define USART_CR1_TE  (1U << 3)
#define USART_CR1_RE  (1U << 2)

// Driver API prototypes
void uart_init(void);
void uart_write_char(uint8_t ch);
uint8_t uart_read_char(void);
void uart_write_string(const char *str);

#endif