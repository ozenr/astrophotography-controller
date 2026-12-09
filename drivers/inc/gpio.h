#ifndef GPIO_H
#define GPIO_H

/* Standard Libraries */
#include <stdint.h>
#include <stddef.h>

/* STM32F4 */
#include "stm32f4xx.h"

typedef enum {
  GPIO_OK,
  GPIO_FAILED,
  GPIO_INVALID_ARGS,
  GPIO_BUSY
} gpio_status_t;

typedef enum {
  GPIO_MODE_INPUT,
  GPIO_MODE_OUTPUT
  GPIO_MODE_ALTERNATE,
  GPIO_MODE_ANALOG
} gpio_mode_t;

typedef enum {
  GPIO_OTYPE_PUSHPULL,
  GPIO_OTYPE_OPENDRAIN
} gpio_otype_t;

typedef struct {
  uint8_t gpio_pin;
} gpio_config_t;

gpio_status_t gpio_init(GPIO_TypeDef *gpio, const gpio_config_t *gpio_config);
gpio_status_t gpio_write(GPIO_TypeDef *gpio);
gpio_status_t gpio_read(GPIO_TypeDef *gpio);

#endif