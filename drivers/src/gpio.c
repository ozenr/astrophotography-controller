/* Header */
#include "gpio.h"

gpio_status_t gpio_init(GPIO_TypeDef *gpio, const gpio_config_t *gpio_config) {
  if (!gpio || !gpio_config) {
    return GPIO_INVALID_ARGS;
  }

  // Enable GPIO Peripheral
  if (gpio == GPIOA) {
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
  } else if (gpio == GPIOB) {
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOBEN;
  } else if (gpio == GPIOC) {
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOCEN;
  } else if (gpio == GPIOD) {
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIODEN;
  } else if (gpio == GPIOE) {
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOEEN;
  } else if (gpio == GPIOH) {
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOHEN;
  } else {
    return GPIO_INVALID_ARGS;
  }


  // Configure GPIO Peripheral
  gpio 

  return GPIO_OK;
}

gpio_status_t gpio_write(GPIO_TypeDef *gpio) { return GPIO_OK; }

gpio_status_t gpio_read(GPIO_TypeDef *gpio) { return GPIO_OK; }
