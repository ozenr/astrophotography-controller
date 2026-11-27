/* Standard Libraries */

/* Internal Libraries */
#include "uart.h"

// Helper to Convert Baud Rate Enum to USARTDIV
static uint32_t calculate_baudrate(uint32_t f_pclk, uart_baud_rate_t baudrate) {
  return (f_pclk + (baudrate / 2U)) / baudrate;
}

void uart_init(USART_TypeDef *usart_regs, const usart_config_t *uart_config) {
  // Enable Specific USART Peripheral
  if (usart_regs == USART1) {
    RCC->APB2ENR |= RCC_APB2ENR_USART1EN;
  } else if (usart_regs == USART2) {
    RCC->APB1ENR |= RCC_APB1ENR_USART2EN;
  } else if (usart_regs == USART6) {
    RCC->APB2ENR |= RCC_APB2ENR_USART6EN;
  }

  // Load Uart Settings onto Control Register
  usart_regs->BRR |=
      calculate_baudrate(uart_config->f_pclk, usart_config->baud_rate);
  usart_regs->CR1 |= uart_config->parity_cfg;
  usart_regs->CR2 |= uart_config->sb_cfg;
  if (usart_config->duplex_cfg) {
    usart_regs->CR3 |= USART_CR3_HDSEL;
  }

  // Enable Uart, RX, and TX
  usart_regs->CR1 |= USART_CR1_UE;
  usart_regs->CR1 |= USART_CR1_RE;
  usart_regs->CR1 |= USART_CR1_TE;
}

uint8_t uart_read(USART_TypeDef *usart_regs) {
  uint8_t data;
  return uint8_data;
}

void uart_write(USART_TypeDef *usart_regs, uint8_t data) {}