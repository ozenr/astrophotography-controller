/* Module Header */
#include "aht20.h"

/* Standard Libraries */
#include <stdint.h>
#include <stddef.h>

/* External Headers */
#include "i2c.h"
#include "delay.h"

/* Commands / Addresses */
#define DEVICE_ADDR 0x38U

#define INIT_CMD 0xBEU
#define INIT_CMD_Param1 0x08U
#define INIT_CMD_Param2 0x00U

#define MEASUREMENT_CMD 0xACU
#define MEASUREMENT_CMD_Param1 0x33U
#define MEASUREMENT_CMD_Param2 0x00U

/* Bit Masks */
#define CALIB_EN_Pos (3U)
#define CALIB_EN_Msk (0x1UL << CALIB_EN_Pos)
#define MEASURE_BUSY_Pos (7U)
#define MEASURE_BUSY_Msk (0x1UL << MEASURE_BUSY_Pos)

/* Command Sequences */
static const uint8_t init_seq[3U] = {INIT_CMD, INIT_CMD_Param1, INIT_CMD_Param2};
static const uint8_t measure_seq[3U] = {MEASUREMENT_CMD, MEASUREMENT_CMD_Param1, MEASUREMENT_CMD_Param2};

/********************* Helpers Start *********************/
static aht20_status_t get_status(I2C_TypeDef *i2c, uint8_t *word) {
  if (!i2c || !word) {
    return AHT20_INVALID_ARGS;
  }

  // Get Word Status To Check For Calibration Bit
  const uint8_t STATUS_WORD_CMD = 0x71U;
  if (i2c_write(i2c, DEVICE_ADDR, &STATUS_WORD_CMD, 1U) != I2C_OK) {
    return AHT20_FAILED;
  }

  if (i2c_read(i2c, DEVICE_ADDR, word, 1U) != I2C_OK) {
    return AHT20_FAILED;
  }

  return AHT20_OK;
}

static aht20_status_t aht20_read(I2C_TypeDef *i2c, uint8_t *buf) {
  if (!i2c || !buf) {
    return AHT20_INVALID_ARGS;
  }

  // Send Measurement Command
  size_t measure_attempts = 0;
  uint8_t status_word = 0x00;
  while (status_word & MEASURE_BUSY_Msk) {
    if (measure_attempts == 5) {
      return AHT20_FAILED;
    }

    // Send Measurement Sequence
    if (i2c_write(i2c, DEVICE_ADDR, measure_seq, sizeof(measure_seq)) != I2C_OK) {
      return AHT20_FAILED;
    }
    delay_ms(80);

    // Get Updated Status
    if (get_status(i2c, &status_word) != AHT20_OK) {
      return AHT20_FAILED;
    }
  }

  // Get Six Bytes
  if (i2c_read(i2c, DEVICE_ADDR, buf, sizeof(buf))) {
    return AHT20_FAILED;
  }
  return AHT20_OK;
}

/********************* Helpers End *********************/

aht20_status_t aht20_init(I2C_TypeDef *i2c) {
  if (!i2c) {
    return AHT20_INVALID_ARGS;
  }

  // Wait For AHT20 To Be Ready - 20ms to reach IDLE, 40ms in IDLE
  delay_ms(60U);

  // Get Current Sensor Status
  uint8_t status_word = 0x00;
  if (get_status(i2c, &status_word) != AHT20_OK) {
    return AHT20_FAILED;
  }

  // Initialize AHT20 (if needed)
  size_t init_attempts = 0;
  while (!(status_word & CALIB_EN_Msk)) {
    if (init_attempts == 5) {
      return AHT20_FAILED;
    }

    // Send Initialization Sequence
    if (i2c_write(i2c, DEVICE_ADDR, init_seq, sizeof(init_seq)) != I2C_OK) {
      return AHT20_FAILED;
    }
    delay_ms(10);

    // Receive New Status Word
    if (get_status(i2c, &status_word) != AHT20_OK) {
      return AHT20_FAILED;
    }

    init_attempts++;
  }

  return AHT20_OK;
}

aht20_status_t aht20_get_temp_C(I2C_TypeDef *i2c, uint8_t *temp) {

}

aht20_status_t aht20_get_temp_F(I2C_TypeDef *i2c, uint8_t *temp) {

}

aht20_status_t aht20_get_humidity(I2C_TypeDef *i2c, uint8_t *temp) {

}

aht20_status_t aht20_soft_reset(I2C_TypeDef *i2c) {

}