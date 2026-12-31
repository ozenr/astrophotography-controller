#ifndef AHT20_H
#define AHT20_H

// External Headers
#include "stm32f4xx.h"

typedef enum {
  AHT20_OK,
  AHT20_I2C_FAILED,
  AHT20_FAILED,
  AHT20_INVALID_ARGS,
  AHT20_TIMEDOUT
} aht20_status_t;

aht20_status_t aht20_init(I2C_TypeDef *i2c);
aht20_status_t aht20_get_temp_C(I2C_TypeDef *i2c, float *temp); // celsius
aht20_status_t aht20_get_humidity(I2C_TypeDef *i2c, float *humidity);
aht20_status_t aht20_get_temp_humidity(I2C_TypeDef *i2c, float *temp, float *humidity);
aht20_status_t aht20_soft_reset(I2C_TypeDef *i2c);

#endif