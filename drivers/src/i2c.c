#include "i2c.h"

static i2c_status_t calculate_ccr(uint32_t *ccr,
                                  const i2c_configuration_t *config) {
  if (!ccr || !config) {
    return I2C_INVALID_ARGS;
  }

  // f = 1/t, thus t = 1/f
  // CCR = (1/2 * t_scl) / tpclk_1
  // CCR = 1/(2 * f_scl) / (1 / fpclk_1)
  // CCR = (fpclk_1 / 2 * f_scl)
  // CCR = (fpclk_1 / 2 * f_scl)
  // CCR = (fpclk_1 / 200 KHz)
  // CCR = (fpclk_1 * 5)

  // Calculate CCR Based On I2C Modes
  switch(config->clk_mode) {
    case I2C_SM:
      *ccr = config->pclk_mhz * 5; // see above for how
      break;
    case I2C_FM:
      // Calculate Based on Duty Cycle
      if (config->duty_cycle == I2C_DUTY_CYCLE_0) {

      } else {

      }

      break;
    default:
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