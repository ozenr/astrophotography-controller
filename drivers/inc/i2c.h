#ifndef I2C_H
#define I2C_H

/* Standard Libraries */
#include <stddef.h>
#include <stdint.h>

/* Project Headers */
#include "gpio.h"
#include "stm32f4xx.h"

typedef enum { I2C_OK, I2C_FAILED, I2C_BUSY, I2C_INVALID_ARGS } i2c_status_t;

typedef enum {
  I2C_SM = 0x0U,
  I2C_FM = I2C_CCR_FS,
} i2c_clk_mode_t;

typedef enum {
  I2C_DUTY_CYCLE_0 = 0x0U,
  I2C_DUTY_CYCLE_1 = 0x1U
} i2c_duty_cycle_t;

typedef struct {
  gpio_pin_t sda;
  gpio_pin_t scl;
  uint32_t pclk_mhz;
  i2c_clk_mode_t clk_mode;
  i2c_duty_cycle_t duty_cycle;
} i2c_configuration_t;

i2c_status_t i2c_init(I2C_TypeDef *i2c, const i2c_configuration_t *config);
i2c_status_t i2c_write(I2C_TypeDef *i2c, uint8_t *buf, const size_t len);
i2c_status_t i2c_read(I2C_TypeDef *i2c, uint8_t *buf, const size_t len);

#endif