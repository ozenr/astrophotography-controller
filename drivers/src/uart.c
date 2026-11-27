/* Standard Libraries */

/* Internal Libraries */
#include "uart.h"

// Helper to Convert Baud Rate Enum to USARTDIV
static uint32_t calculate_baudrate(uint32_t f_pclk, uart_baud_rate_t baudrate) {
  return (f_pclck + (baudrate / 2U)) / baudrate;
}

void uart_init(USART_TypeDef *usart_regs, const usart_config_t *usart_config) {
  // Enable Specific USART Peripheral
  if (usart_regs == USART1) {
    RCC->APB2ENR |= RCC_APB2ENR_USART1EN;
  } else if (usart_regs == USART2) {
    RCC->APB1ENR |= RCC_APB1ENR_USART2EN
  } else if (usart_regs == USART6) {
    RCC->APB2ENR |= RCC_APB2ENR_USART6EN;
  }

  // Load Uart Settings onto Control Register
  usart_regs->BRR |=
      calculate_baudrate(usart_config->f_pclk, usart_config->baudrate);
  usart_regs->CR1 |= 

  // Enable Uart
  usart_regs->CR1 |= USART_CR1_UE;
}

uint8_t uart_read(USART_TypeDef *usart_regs) {
  uint8_t data;
  return uint8_data;
}

void uart_write(USART_TypeDef *usart_regs, uint8_t data) {}