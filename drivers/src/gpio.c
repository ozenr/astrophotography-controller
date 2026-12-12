/* Header */
#include "gpio.h"

/* Standard C Libraries */

gpio_status_t gpio_init(GPIO_TypeDef *gpio, const gpio_config_t *gpio_config,
                        uint32_t pin) {
  if (!gpio || !gpio_config) {
    return GPIO_INVALID_ARGS;
  }

  // Enable GPIO Peripheral Clock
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

  /* Configure GPIO Peripheral */

  // GPIO MODE
  uint32_t moder_shift = pin * 2U;
  gpio->MODER &= ~(0x3U << moder_shift);
  gpio->MODER |= ((gpio_config->function_mode & 0x3U) << moder_shift);

  // configure AFR if alternate function
  if (gpio_config->function_mode == GPIO_MODER_ALTERNATE) {
    // determine if AFRL or AFRH
    bool afr_reg = (pin >= 8U);
    uint32_t afr_shift = afr_reg ? ((pin - 8U) * 4U) : (pin * 4U);
    gpio->AFR[afr_reg] &= ~(0xFU << afr_shift);
    gpio->AFR[afr_reg] |= ((gpio_config->function_selection) << afr_shift);
  }

  // OUTPUT TYPE
  uint32_t otyper_shift = pin * 1U;
  gpio->OTYPER &= ~(0x1U << otyper_shift);
  gpio->OTYPER |= (gpio_config->output_mode << otyper_shift);

  // OUTPUT SPEED
  uint32_t ospeed_shift = pin * 2U;
  gpio->OSPEEDR &= ~(0x3U << ospeed_shift);
  gpio->OSPEEDR |= ((gpio_config->output_speed) << ospeed_shift);

  // PULL-UP / PULL DOWN
  uint32_t pupdr_shift = pin * 2U;
  gpio->PUPDR &= ~(0x3U << pupdr_shift);
  gpio->PUPDR |= ((gpio_config->pupdr_mode) << pupdr_shift);

  return GPIO_OK;
}

gpio_status_t gpio_out(GPIO_TypeDef *gpio, uint32_t pin, bool state) {
  if (!gpio) {
    return GPIO_INVALID_ARGS;
  }

  // Set Corresponding ODR HIGH / LOW
  if (state) {
    gpio->BSRR = (0x1U << pin);
  } else {
    gpio->BSRR = (0x1U << (pin + 16U));
  }

  return GPIO_OK;
}

gpio_status_t gpio_in(GPIO_TypeDef *gpio, uint32_t pin, bool *state) {
  if (!gpio || !state) {
    return GPIO_INVALID_ARGS;
  }

  // Get Status on Corresponding IDR
  *state = (gpio->IDR & (0x1U << pin));
  return GPIO_OK;
}
