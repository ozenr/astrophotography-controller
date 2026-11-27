#ifndef UART_H
#define UART_H

/* Standard Libraries */
#include <stdint.h>

/* Internal Libraries */
#include <stm32f4xx.h>

// Accepted Uart Baud Rates
typedef enum {
  USART_BAUD_2400 = 2400U,
  USART_BAUD_9600 = 9600U,
  USART_BAUD_19200 = 19200U,
  USART_BAUD_57600 = 57600U,
  USART_BAUD_115200 = 115200U
} uart_baud_rate_t;

typedef enum {

} uart_word_length;

// Configuration
typedef struct {
  uint32_t f_pclk;
  uart_baud_rate_t baud_rate;
} uart_config_t;

/*
@brief Initializes UART
*/
void uart_init(USART_TypeDef *usart_regs, const uart_config_t *usart_config);
uint8_t uart_read(USART_TypeDef *usart_regs);
void uart_write(USART_TypeDef *usart_regs, uint8_t data);

#endif