#include "uart.h"

void uart_init(void)
{
    // 1. Enable clocks : GPIOA on AHB1 (Bit 0), USART2 on APB1 (Bit 17)
    RCC_AHB1ENR |= (1U << 0);
    RCC_APB1ENR |= (1U << 17);

    // 2. Configure PA2 (TX) and PA3 (RX) mode to Alternate Function ('10')
    GPIOA_MODER &= ~((3U<<4) | (3U<<6)); // clear bits 4,5 and 6,7
    GPIOA_MODER |=  ((2U<<4) | (2U<<6)); // Set bits to 10 (AF mode)

    // Enable Pull-up on PA3 (RX) for stable idle state
    GPIOA_PUPDR &= ~(3U << 6);
    GPIOA_PUPDR |=  (1U << 6);

    // 3. Select AF7 (USART2) for PA2 and PA3 in AFRL
    GPIOA_AFRL &= ~((0xFU << 8) | (0xFU << 12));
    GPIOA_AFRL |=  ((0x7U << 8) | (0x7U << 12));
    
    // 4. Set Baud Rate to 115200 @ 16 MHz
    // USARTDIV = 16,000,000 / (16 * 115200) = 8.680555
    // Mantissa = 8, Fraction = 0.680555 * 16 = 11 (0xB) -> BRR = 0x8B
    USART2_BRR = 0x8B;

    // Enable Transmitter, Receiver and USART Peripheral
    USART2_CR1 = USART_CR1_TE | USART_CR1_RE | USART_CR1_UE | USART_CR1_RXNEIE;

    // Enable USART2 interrupt in NVIC
    NVIC_ISER1 |= USART_NVIC_EN;
}

void uart_write_char(uint8_t ch)
{
    // Wait until Transmit Data Register is Empty (TXE bit = 1)
    while(!(USART2_SR & USART_SR_TXE));
    USART2_DR = (ch & 0xFF);
}

uint8_t uart_read_char(void)
{
    // Wait until Read Data Register is Not Empty (RXNE bit = 1)
    while(!(USART2_SR & USART_SR_RXNE));
    return (uint8_t)(USART2_DR & 0xFF);
}

void uart_write_string(const char *str)
{
    while (*str) {
        uart_write_char((uint8_t)*str++);
    }

}