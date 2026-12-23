#include "i2c.h"

static i2c_status_t calculate_ccr(uint32_t *ccr,
                                  const i2c_configuration_t *config) {
  if (!ccr || !config) {
    return I2C_INVALID_ARGS;
  }

  return I2C_OK;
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

  // Peripheral FREQ Configuration
  if (config->pclk_mhz < 2UL || config->pclk_mhz > 50UL) {
    return I2C_INVALID_ARGS;
  }
  i2c->CR2 &= ~(I2C_CR2_FREQ);
  i2c->CR2 |= (config->pclk_mhz << I2C_CR2_FREQ_POS);

  // Clock Configuration

  // Enable Peripheral
  i2c->CR1 &= ~(I2C_CR1_PE);
  i2c->CR1 |= I2C_CR1_PE;

  return I2C_OK;
}

i2c_status_t i2c_write(I2C_TypeDef *i2c, uint8_t *buf, const size_t len) {}

i2c_status_t i2c_read(I2C_TypeDef *i2c, uint8_t *buf, const size_t len) {}