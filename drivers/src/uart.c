/* Standard Libraries */

/* Internal Libraries */
#include "uart.h"

// Helper to Convert Baud Rate Enum to USARTDIV
static uint32_t calculate_baudrate(uint32_t f_pclk, uart_baud_rate_t baudrate) {
  return (f_pclk + (baudrate / 2U)) / baudrate;
}

uart_status_t uart_init(USART_TypeDef *usart,
                        const uart_config_t *uart_config) {
  // Error Check
  if (!usart || !uart_config) {
    return UART_INVALID_ARGS;
  }

  // Build and Enable GPIO
  gpio_config_t uart_pin_cfg = {.function_mode = GPIO_MODER_ALTERNATE,
                                .function_selection = uart_config->tx.af,
                                .output_mode = GPIO_OTYPER_PUSHPULL,
                                .output_speed = GPIO_OSPEED_LOW_SPEED,
                                .pupdr_mode = GPIO_PUPDR_NONE};

  // Enable Specific USART Peripheral
  if (usart == USART1) {
    RCC->APB2ENR |= RCC_APB2ENR_USART1EN;
  } else if (usart == USART2) {
    RCC->APB1ENR |= RCC_APB1ENR_USART2EN;
  } else if (usart == USART6) {
    RCC->APB2ENR |= RCC_APB2ENR_USART6EN;
  } else {
    return UART_INVALID_ARGS;
  }

  // Ensure UART, TX, and RX is Disabled First
  usart->CR1 &= ~(USART_CR1_UE);
  usart->CR1 &= ~(USART_CR1_RE);
  usart->CR1 &= ~(USART_CR1_TE);

  // Load Uart Settings onto Control Register
  usart->BRR = calculate_baudrate(uart_config->f_pclk, uart_config->baud_rate);
  usart->CR1 |= uart_config->parity_cfg;
  usart->CR2 |= uart_config->sb_cfg;

  // Initialize GPIO based on HALF / FULL DUPLEX
  if (uart_config->duplex_cfg) {
    uart_pin_cfg.output_mode = GPIO_OTYPER_OPENDRAIN;
    uart_pin_cfg.pupdr_mode = GPIO_PUPDR_PULLUP;
    if (gpio_init(uart_config->tx.port, &uart_pin_cfg, uart_config->tx.pin) !=
        GPIO_OK) {
      return UART_FAILED;
    }

    usart->CR3 |= USART_CR3_HDSEL;
  } else {
    // Initialize Full Duplex
    if (gpio_init(uart_config->tx.port, &uart_pin_cfg, uart_config->tx.pin) !=
        GPIO_OK) {
      return UART_FAILED;
    }

    // reconfigure for rx
    uart_pin_cfg.function_selection = uart_config->rx.af;
    uart_pin_cfg.pupdr_mode = GPIO_PUPDR_PULLUP;
    if (gpio_init(uart_config->rx.port, &uart_pin_cfg, uart_config->rx.pin) !=
        GPIO_OK) {
      return UART_FAILED;
    }
  }

  // Make Sure In Asynch Mode
  usart->CR2 &= ~(USART_CR2_CLKEN);

  // Enable Uart, RX, and TX
  usart->CR1 |= USART_CR1_UE;
  usart->CR1 |= USART_CR1_RE;
  usart->CR1 |= USART_CR1_TE;

  return UART_OK;
}

uart_status_t uart_write(USART_TypeDef *usart, uint8_t *buf, const size_t len) {
  // Error Check Arguments
  if (!usart || !buf) {
    return UART_INVALID_ARGS;
  }

  if (len == 0) {
    return UART_OK;
  }

  // Transmit Data
  for (size_t i = 0; i < len; i++) {
    // Wait for TDR to be empty
    while (!(usart->SR & USART_SR_TXE)) {
    }

    // Store Data in TDR
    usart->DR = *(buf + i);
  }

  // Wait For Hardware to Detect UART is Complete
  while (!(usart->SR & USART_SR_TC)) {
  }

  return UART_OK;
}

uart_status_t uart_read(USART_TypeDef *usart, uint8_t *buf, const size_t len) {
  if (!usart || !buf) {
    return UART_INVALID_ARGS;
  }

  // Receive Data
  for (size_t i = 0; i < len; i++) {
    // Wait for RDR to be Empty
    while (!(usart->SR & USART_SR_RXNE)) {
    }

    // Store Data in Buffer
    *(buf + i) = (uint8_t)(usart->DR & USART_DR_DR);
  }

  return UART_OK;
}