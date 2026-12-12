#ifndef GPIO_H
#define GPIO_H

/* Standard Libraries */
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* STM32F4 */
#include "stm32f4xx.h"

typedef enum {
  GPIO_OK,
  GPIO_FAILED,
  GPIO_INVALID_ARGS,
} gpio_status_t;

typedef enum {
  GPIO_MODER_INPUT = 0x00U,
  GPIO_MODER_OUTPUT = 0x01U,
  GPIO_MODER_ALTERNATE = 0x02U,
  GPIO_MODER_ANALOG = 0x03U
} gpio_moder_t;

typedef enum {
  GPIO_AF0 = 0x00U,
  GPIO_AF1 = 0x01U,
  GPIO_AF2 = 0x02U,
  GPIO_AF3 = 0x03U,
  GPIO_AF4 = 0x04U,
  GPIO_AF5 = 0x05U,
  GPIO_AF6 = 0x06U,
  GPIO_AF7 = 0x07U,
  GPIO_AF8 = 0x08U,
  GPIO_AF9 = 0x09U,
  GPIO_AF10 = 0x0AU,
  GPIO_AF11 = 0x0BU,
  GPIO_AF12 = 0x0CU,
  GPIO_AF13 = 0x0DU,
  GPIO_AF14 = 0x0EU,
  GPIO_AF15 = 0x0FU
} gpio_afr_t;

typedef enum {
  GPIO_OTYPER_PUSHPULL = 0x0U,
  GPIO_OTYPER_OPENDRAIN = 0x1U
} gpio_otyper_t;

typedef enum {
  GPIO_OSPEED_LOW_SPEED = 0x00U,
  GPIO_OSPEED_MED_SPEED = 0x01U,
  GPIO_OSPEED_HIGH_SPEED = 0x02U,
  GPIO_OSPEED_VERYHIGH_SPEED = 0x03U
} gpio_ospeed_t;

typedef enum {
  GPIO_PUPDR_NONE = 0x00U,
  GPIO_PUPDR_PULLUP = 0x01U,
  GPIO_PUPDR_PULLDOWN = 0x02U,
} gpio_pupdr_t;

/* Gpio Configuration for Driver*/
typedef struct {
  gpio_moder_t function_mode;
  gpio_afr_t function_selection;
  gpio_otyper_t output_mode;
  gpio_ospeed_t output_speed;
  gpio_pupdr_t pupdr_mode;
} gpio_config_t;

/* Gpio Pin Configuration for Alternate Functions (I2C, UART in this case) */
typedef struct {
  GPIO_TypeDef *port;
  uint32_t pin;
  gpio_afr_t af;
} gpio_pin_t;

gpio_status_t gpio_init(GPIO_TypeDef *gpio, const gpio_config_t *gpio_config,
                        uint32_t pin);
gpio_status_t gpio_out(GPIO_TypeDef *gpio, uint32_t pin, bool state);
gpio_status_t gpio_in(GPIO_TypeDef *gpio, uint32_t pin, bool *state);

#endif