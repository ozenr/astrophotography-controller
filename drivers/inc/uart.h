#ifndef UART_H
#define UART_H

/* Standard Libraries */
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* Internal Libraries */
#include "gpio.h"
#include "stm32f4xx.h"

// UART Status Returns
typedef enum {
  UART_OK,
  UART_FAILED,
  UART_BUSY,
  UART_INVALID_ARGS
} uart_status_t;

// Accepted Uart Baud Rates
typedef enum {
  UART_BAUD_2400 = 2400U,
  UART_BAUD_9600 = 9600U,
  UART_BAUD_19200 = 19200U,
  UART_BAUD_57600 = 57600U,
  UART_BAUD_115200 = 115200U
} uart_baud_rate_t;

typedef enum {
  UART_PARITY_NONE = 0x0U,
  UART_PARITY_EVEN = (USART_CR1_M | USART_CR1_PCE),
  UART_PARITY_ODD = (USART_CR1_M | USART_CR1_PCE | USART_CR1_PS)
} uart_parity_t;

typedef enum {
  UART_1_STOP_BIT = 0x00U,
  UART_0_5_STOP_BIT = USART_CR2_STOP_0,
  UART_2_STOP_BIT = USART_CR2_STOP_1,
  UART_1_5_STOP_BIT = (USART_CR2_STOP_0 | USART_CR2_STOP_1)
} uart_stop_bit_t;

// UART Configuration
typedef struct {
  gpio_pin_t tx;
  gpio_pin_t rx;
  uint32_t f_pclk;
  bool duplex_cfg; // true = half duplex, false = full duplex
  uart_baud_rate_t baud_rate;
  uart_parity_t parity_cfg;
  uart_stop_bit_t sb_cfg;
} uart_config_t;

/*
@brief Initializes UART
*/
uart_status_t uart_init(USART_TypeDef *usart,
                        const uart_config_t *usart_config);
uart_status_t uart_read(USART_TypeDef *usart, uint8_t *buf, const size_t len);
uart_status_t uart_write(USART_TypeDef *usart, uint8_t *buf, const size_t len);

#endif