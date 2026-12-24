#include "i2c.h"

static i2c_status_t calculate_ccr_trise(uint32_t *ccr, uint32_t *trise,
                                  const i2c_config_t *config) {
  if (!ccr || !trise || !config) {
    return I2C_INVALID_ARGS;
  }

  // SM: 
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
      *trise = (config->pclk_mhz * 1U) + 1;
      break;
    case I2C_FM:
      // WIP: functionality for fast mode
      return I2C_INVALID_ARGS;
    default:
      return I2C_INVALID_ARGS;
  }

  return I2C_OK;
}

i2c_status_t i2c_init(I2C_TypeDef *i2c, const i2c_config_t *config) {
  if (!i2c || !config) {
    return I2C_INVALID_ARGS;
  }

  // Configure GPIO
  gpio_config_t i2c_pin_cfg = {
    .function_mode = GPIO_MODER_ALTERNATE,
    .function_selection = config->sda.af,
    .output_mode = GPIO_OTYPER_OPENDRAIN,
    .output_speed = GPIO_OSPEED_HIGH_SPEED,
    .pupdr_mode = GPIO_PUPDR_PULLUP
  };

  // Reset I2C
  i2c->CR1 |= I2C_CR1_SWRST;
  i2c->CR1 &= ~(I2C_CR1_SWRST);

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

  // Initialize GPIO; SCL & SDA pins
  if (gpio_init(config->sda.port, &i2c_pin_cfg, config->sda.pin) != GPIO_OK) {
    return I2C_FAILED;
  }

  // reconfigure for SCL
  i2c_pin_cfg.function_selection = config->scl.af;
  if (gpio_init(config->scl.port, &i2c_pin_cfg, config->scl.pin) != GPIO_OK) {
    return I2C_FAILED;
  }

  // Peripheral FREQ Configuration
  if (config->pclk_mhz < 2UL || config->pclk_mhz > 50UL) {
    return I2C_INVALID_ARGS;
  }
  i2c->CR2 &= ~(I2C_CR2_FREQ);
  i2c->CR2 |= (config->pclk_mhz << I2C_CR2_FREQ_Pos);

  // Clock Configuration
  i2c->CCR &= ~(I2C_CCR_CCR);
  i2c->TRISE &= ~(I2C_TRISE_TRISE);
  uint32_t ccr, trise;
  if (calculate_ccr_trise(&ccr, &trise, config) == I2C_INVALID_ARGS) {
    return I2C_INVALID_ARGS;
  }

  // CCR Configuration
  i2c->CCR |= ccr;
  i2c->CCR &= ~(I2C_CCR_FS);
  i2c->CCR |= (config->clk_mode << I2C_CCR_FS_Pos);

  // TRISE Configuration
  i2c->TRISE |= trise;

  // Enable and Start I2C
  i2c->CR1 &= ~(I2C_CR1_PE);
  i2c->CR1 |= I2C_CR1_PE;
  i2c->CR1 &= ~(I2C_CR1_START);
  i2c->CR1 |= I2C_CR1_START;

  return I2C_OK;
}

i2c_status_t i2c_write(I2C_TypeDef *i2c, uint8_t addr, uint8_t *buf, const size_t len) {
  if (!i2c || !buf) {
    return I2C_INVALID_ARGS;
  }

  return I2C_OK;
}

i2c_status_t i2c_read(I2C_TypeDef *i2c, uint8_t addr, uint8_t *buf, const size_t len) {
  if (!i2c || !buf) {
    return I2C_INVALID_ARGS;
  }
  
  return I2C_OK;
}