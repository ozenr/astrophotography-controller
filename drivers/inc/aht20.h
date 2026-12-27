#ifndef AHT20_H
#define AHT20_H

// Standard Libaries
#include <stdint.h>
#include <stddef.h>

// I2C Driver
#include "i2c.h"

typedef enum {
  AHT20_OK,
  AHT20_FAILED,
  AHT20_INVALID_ARGS,
  AHT20_BUSY
} aht20_status_t;

aht20_status_t aht20_init(I2C_TypeDef *i2c);

#endif