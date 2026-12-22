#include "i2c.h"

static uint8_t calculate_freq(uint32_t pclk_mhz) {
  uint8_t freq;

  return freq;
}

static uint16_t calculate_ccr(const i2c_configuration_t *config) {
  uint16_t ccr;

  return ccr;
}

i2c_status_t i2c_init(I2C_TypeDef *i2c, const i2c_configuration_t *config) {
  if (!i2c || !config) {
    return I2C_INVALID_ARGS;
  }

  // Enable Specific Peripheral
  if (i2c == I2C1) {
    RCC->APB1ENR |= RCC_APB1ENR_I2C1EN;
  } else if (i2c == I2C2) {
    RCC->APB1ENR |= RCC_APB1ENR_I2C2EN;
  } else if (i2c == I2C3) {
    RCC->APB1ENR |= RCC_APB1ENR_I2C3EN;
  } else {
    return I2C_INVALID_ARGS;
  }

  // Clock Configuration
  
  
  // Enable Peripheral
  i2c->CR1 &= ~(I2C_CR1_PE);
  i2c->CR1 |= I2C_CR1_PE;
}

i2c_status_t i2c_write(I2C_TypeDef *i2c, uint8_t *buf, const size_t len) {}

i2c_status_t i2c_read(I2C_TypeDef *i2c, uint8_t *buf, const size_t len) {}