/* Standard Libraries */

/* Internal Libraries */
#include "uart.h"

// Helper to Convert Baud Rate Enum to USARTDIV
static uint32_t calculate_baudrate(uint32_t f_pclk, uart_baud_rate_t baudrate) {
  return (f_pclk + (baudrate / 2U)) / baudrate;
}

uart_status_t uart_init(USART_TypeDef *usart_regs,
                        const usart_config_t *uart_config) {
  // Error Check
  if (!usart_regs || !uart_config) {
    return UART_INVALID_ARGS;
  }

  // Enable Specific USART Peripheral
  if (usart_regs == USART1) {
    RCC->APB2ENR |= RCC_APB2ENR_USART1EN;
  } else if (usart_regs == USART2) {
    RCC->APB1ENR |= RCC_APB1ENR_USART2EN;
  } else if (usart_regs == USART6) {
    RCC->APB2ENR |= RCC_APB2ENR_USART6EN;
  } else {
    return UART_INVALID_ARGS;
  }

  // Ensure UART, TX, and RX is Disabled First
  usart_regs->CR1 &= ~(USART_CR1_UE);
  usart_regs->CR1 &= ~(USART_CR1_RE);
  usart_regs->CR1 &= ~(USART_CR1_TE);

  // Load Uart Settings onto Control Register
  usart_regs->BRR =
      calculate_baudrate(uart_config->f_pclk, usart_config->baud_rate);
  usart_regs->CR1 |= uart_config->parity_cfg;
  usart_regs->CR2 |= uart_config->sb_cfg;
  if (usart_config->duplex_cfg) {
    usart_regs->CR3 |= USART_CR3_HDSEL;
  }

  // Make Sure In Asynch Mode
  usart_regs->CR2 &= ~(USART_CR2_CLKEN);

  // Enable Uart, RX, and TX
  usart_regs->CR1 |= USART_CR1_UE;
  usart_regs->CR1 |= USART_CR1_RE;
  usart_regs->CR1 |= USART_CR1_TE;

  return UART_OK;
}

uart_status_t uart_write(USART_TypeDef *usart_regs, uint8_t *buf,
                         const size_t len) {
  // Error Check Arguments
  if (!usart_regs || !buf) {
    return UART_INVALID_ARGS;
  }

  if (len == 0) {
    return UART_OK;
  }

  // Transmit Data
  for (size_t i = 0; i < len; i++) {
    // Wait for TDR to be empty
    while (!(usart_regs->SR & USART_SR_TXE)) {
    }

    // Store Data in TDR
    usart_regs->DR = *(buf + i);
  }

  // Wait For Hardware to Detect UART is Complete
  while (!(usart_regs->SR & USART_SR_TC)) {
  }

  return UART_OK;
}

uart_status_t read(USART_TypeDef *usart_regs, uint8_t *buf, const size_t len) {
  if (!usart_regs || !buf) {
    return UART_INVALID_ARGS;
  }

  // Receive Data
  for (size_t i = 0; i < len; i++) {
    // Wait for RDR to be Empty
    while (!(usart_regs->SR & USART_SR_RXNE)) {
    }

    // Store Data in Buffer
    *(buf + i) = (uint8_t)(usart_regs->DR & USART_DR_DR);
  }

  return UART_OK;
}