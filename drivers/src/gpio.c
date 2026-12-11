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
  uint32_t pin = gpio_config->gpio_pin_num;
  uint32_t moder_shift = pin * 2U;
  gpio->MODER &= ~(0x3U << moder_shift);
  gpio->MODER |= ((gpio_config->function_mode & 0x3U) << moder_shift);

  uint32_t otyper_shift = pin * 1U;
  gpio->OTYPER &= ~(otyper_shift);
  gpio->OTYPER |= (gpio_config->output_mode << otyper_shift);

  return GPIO_OK;
}

gpio_status_t gpio_write(GPIO_TypeDef *gpio) { return GPIO_OK; }

gpio_status_t gpio_read(GPIO_TypeDef *gpio) { return GPIO_OK; }
