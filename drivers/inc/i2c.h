#ifndef I2C_H
#define I2C_H

/* Standard Libraries */
#include <stddef.h>
#include <stdint.h>

/* Project Headers */
#include "gpio.h"
#include "stm32f4xx.h"

typedef enum { I2C_OK, I2C_FAILED, 
  I2C_BUSY, 
  I2C_INVALID_ARGS 
} i2c_status_t;

typedef enum { 
  I2C_SM = 0x0U,
  I2C_FM = I2C_CCR_FS,
} i2c_clk_mode_t;

typedef enum {

} i2c_clock_cfg_t;

typedef struct {
  i2c_clk_mode_t clk_mode;
  uint32_t pclk_mhz;
  gpio_pin_t sda;
  gpio_pin_t scl;
} i2c_configuration_t;

i2c_status_t i2c_init(I2C_TypeDef *i2c, const i2c_configuration_t *config);
i2c_status_t i2c_write(I2C_TypeDef *i2c, uint8_t *buf, const size_t len);
i2c_status_t i2c_read(I2C_TypeDef *i2c, uint8_t *buf, const size_t len);

#endif