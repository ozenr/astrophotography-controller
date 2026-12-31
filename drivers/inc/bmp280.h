#ifndef BMP280_H
#define BMP280_H

// External Headers
#include "stm32f4xx.h"

typedef enum {
  BMP280_OK,
  BMP280_TIMEDOUT,
  BMP280_FAILED,
  BMP280_I2C_FAILED,
  BMP280_INVALID_ARGS
} bmp280_status_t;

bmp280_status_t bmp280_init(I2C_TypeDef *i2c);
bmp280_status_t bmp280_get_pressure(I2C_TypeDef *i2c, float *pressure);
bmp280_status_t bmp280_get_temp_C(I2C_TypeDef *i2c, float *temp);
bmp280_status_t bmp280_get_temp_pressure(I2C_TypeDef *i2c, float *temp, float *pressure);

#endif