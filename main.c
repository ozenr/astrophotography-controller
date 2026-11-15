// Standard Libraries
#include <stdint.h>

// STM32 Header
#include "stm32f4xx.h"

#define LED_PIN GPIO_ODR_OD5 // 5U GPIO_ODR_OD5 // pin 5

int main(void) {
  // Enable GPIOA Clock
  RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;

  // Clear and Set GPIOA PIN 5
  GPIOA->MODER &= ~GPIO_MODER_MODER5;
  GPIOA->MODER |= GPIO_MODER_MODER5_0;

  // do two dummy reads
  volatile uint32_t dummy_read;
  dummy_read = RCC->AHB1ENR;
  dummy_read = RCC->AHB1ENR;

  // Get Output
  while (1) {
    GPIOA->ODR ^= LED_PIN;
    for (uint32_t i = 0; i < 1000000; ++i);
  }

  return 0;
}