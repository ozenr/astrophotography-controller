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
  switch (config->clk_mode) {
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

  // Check If Within Bit Mask
  if (*ccr > I2C_CCR_CCR || *trise > I2C_TRISE_TRISE) {
    return I2C_INVALID_ARGS;
  }

  return I2C_OK;
}

// check for NACK
static i2c_status_t nack_check(I2C_TypeDef *i2c) {
  if (!i2c) {
    return I2C_INVALID_ARGS;
  }

  if (i2c->SR1 & I2C_SR1_AF) {
    i2c->SR1 &= ~I2C_SR1_AF;
    i2c->CR1 |= I2C_CR1_STOP;
    return I2C_FAILED;
  }

  return I2C_OK;
}

i2c_status_t i2c_init(I2C_TypeDef *i2c, const i2c_config_t *config) {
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

  // Configure GPIO
  gpio_config_t i2c_pin_cfg = {.function_mode = GPIO_MODER_ALTERNATE,
                               .function_selection = config->sda.af,
                               .output_mode = GPIO_OTYPER_OPENDRAIN,
                               .output_speed = GPIO_OSPEED_HIGH_SPEED,
                               .pupdr_mode = GPIO_PUPDR_PULLUP};

  // Initialize GPIO; SCL & SDA pins
  if (gpio_init(config->sda.port, &i2c_pin_cfg, config->sda.pin) != GPIO_OK) {
    return I2C_FAILED;
  }

  // reconfigure for SCL
  i2c_pin_cfg.function_selection = config->scl.af;
  if (gpio_init(config->scl.port, &i2c_pin_cfg, config->scl.pin) != GPIO_OK) {
    return I2C_FAILED;
  }

  // Enable & Reset I2C (Analog Filter Errata)
  i2c->CR1 |= I2C_CR1_SWRST;
  i2c->CR1 &= ~(I2C_CR1_PE);
  i2c->CR1 &= ~(I2C_CR1_SWRST);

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
  i2c->CCR |= (ccr & I2C_CCR_CCR);
  i2c->CCR &= ~(I2C_CCR_FS);
  i2c->CCR |= (config->clk_mode << I2C_CCR_FS_Pos);

  // TRISE Configuration
  i2c->TRISE |= (trise & I2C_TRISE_TRISE);

  // Enable I2C
  i2c->CR1 |= I2C_CR1_PE;
  return I2C_OK;
}

i2c_status_t i2c_write(I2C_TypeDef *i2c, const uint8_t addr, const uint8_t *buf,
                       const size_t len) {
  if (!i2c || !buf) {
    return I2C_INVALID_ARGS;
  }

  if (len == 0) {
    return I2C_OK;
  }

  // I2C START Condition
  i2c->CR1 &= ~(I2C_CR1_START);
  i2c->CR1 |= I2C_CR1_START;

  // Wait For Start Bit to Set From Hardware
  while (!(i2c->SR1 & I2C_SR1_SB)) {
  }

  // Write Address to DR First
  i2c->DR =
      (uint8_t)(addr << 1); // register address; shift 1 to ensure LSB is RESET

  // Wait For ADDR Bit / Check For NACK
  while (!(i2c->SR1 & (I2C_SR1_ADDR | I2C_SR1_AF))) {
  }

  // Check For NACK
  if (nack_check(i2c) != I2C_OK) {
    return I2C_FAILED;
  }

  // Clear ADDR Bit (SR1 & SR2 READ)
  (void)i2c->SR1;
  (void)i2c->SR2;

  // Transmit Data
  for (size_t i = 0; i < len; ++i) {
    // Wait for Shift Register Empty / Check For NACK
    while (!(i2c->SR1 & (I2C_SR1_TXE | I2C_SR1_AF))) {
    }

    // Check For NACK
    if (nack_check(i2c) != I2C_OK) {
      return I2C_FAILED;
    }

    // Store Bit in Shift Register
    i2c->DR = *(buf + i);
  }

  // Wait for Byte Transfer to Finish
  while (!(i2c->SR1 & (I2C_SR1_BTF | I2C_SR1_AF))) {
  }

  if (nack_check(i2c) != I2C_OK) {
    return I2C_FAILED;
  }

  // I2C STOP Condition
  i2c->CR1 &= ~(I2C_CR1_STOP);
  i2c->CR1 |= I2C_CR1_STOP;
  return I2C_OK;
}

i2c_status_t i2c_read(I2C_TypeDef *i2c, const uint8_t addr, uint8_t *buf,
                      const size_t len) {
  if (!i2c || !buf) {
    return I2C_INVALID_ARGS;
  }

  if (len == 0) {
    return I2C_OK;
  }

  // Enable ACK and Clear POS
  i2c->CR1 |= I2C_CR1_ACK;
  i2c->CR1 &= ~(I2C_CR1_POS); // only set if len == 2

  // I2C START Condition
  i2c->CR1 &= ~(I2C_CR1_START);
  i2c->CR1 |= I2C_CR1_START;

  // Wait For Start Bit to Set From Hardware
  while (!(i2c->SR1 & I2C_SR1_SB)) {
  }

  // Write Address to DR First
  i2c->DR = (uint8_t)((addr << 1) |
                      0x01U); // register address; insert 1 to LSB for READ

  // Wait For ADDR Bit / Check For NACK
  while (!(i2c->SR1 & (I2C_SR1_ADDR | I2C_SR1_AF))) {
  }

  // Check For NACK
  if (nack_check(i2c) != I2C_OK) {
    return I2C_FAILED;
  }

  // Receive Procedure For Single Byte
  if (len == 1) {
    i2c->CR1 &= ~(I2C_CR1_ACK);

    // Clear ADDR Bit (SR1 & SR2 READ)
    (void)i2c->SR1;
    (void)i2c->SR2;

    // Set Stop Condition
    i2c->CR1 |= I2C_CR1_STOP;
    while (!(i2c->SR1 & I2C_SR1_RXNE)) {
    }

    // Receive Single Byte
    buf[0] = (uint8_t)i2c->DR;

    // Receive Procedure For 2 Bytes
  } else if (len == 2) {
    i2c->CR1 &= ~(I2C_CR1_ACK);
    i2c->CR1 |= I2C_CR1_POS;

    // Clear ADDR Bit (SR1 & SR2 READ)
    (void)i2c->SR1;
    (void)i2c->SR2;

    // Wait for DATA1 in DR & DATA2 in Shift Register
    while (!(i2c->SR1 & I2C_SR1_BTF)) {
    }

    // Set Stop Condition
    i2c->CR1 |= I2C_CR1_STOP;

    // Receive 2 Bytes
    buf[0] = i2c->DR;
    buf[1] = i2c->DR;

    // Receive Procedure For N > 2 bytes
  } else {
    // Clear ADDR Bit (SR1 & SR2 READ)
    (void)i2c->SR1;
    (void)i2c->SR2;

    // Receive N-3 Bytes
    for (size_t i = 0; i < len - 3; ++i) { // -3: N-2 & -1 for indexing
      // Wait for Shift Register To Be Filled / Check For NACK
      while (!(i2c->SR1 & I2C_SR1_RXNE)) {
      }

      // Store Bit in Shift Register
      *(buf + i) = (uint8_t)i2c->DR;
    }

    // Wait for DATA N-2 in DR & DATA N-1 in Shift Register
    while (!(i2c->SR1 & I2C_SR1_BTF)) {
    }

    // Set NACK
    i2c->CR1 &= ~(I2C_CR1_ACK);

    // Receive N-2 Byte
    buf[len - 3] = (uint8_t)i2c->DR;

    // Wait for DATA N-1 in DR & DATA N in Shift Register
    while (!(i2c->SR1 & I2C_SR1_BTF)) {
    }

    // Set Stop Condition
    i2c->CR1 |= I2C_CR1_STOP;

    // Receive Last 2 Bytes
    buf[len - 2] = i2c->DR;
    buf[len - 1] = i2c->DR;
  }

  // Reset POS
  i2c->CR1 &= ~I2C_CR1_POS;
  return I2C_OK;
}