#ifndef AHT20_H
#define AHT20_H

// External Headers
#include "stm32f4xx.h"

typedef enum {
  AHT20_OK,
  AHT20_FAILED,
  AHT20_INVALID_ARGS,
  AHT20_BUSY
} aht20_status_t;

aht20_status_t aht20_init(I2C_TypeDef *i2c);
aht20_status_t aht20_read(I2C_TypeDef *i2c, uint8_t *buf);

#endif