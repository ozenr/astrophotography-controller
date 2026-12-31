/* Module Header */
#include "aht20.h"

/* Standard Libraries */
#include <stddef.h>
#include <stdint.h>

/* External Headers */
#include "delay.h"
#include "i2c.h"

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
static const uint8_t init_seq[3U] = {INIT_CMD, INIT_CMD_Param1,
                                     INIT_CMD_Param2};
static const uint8_t measure_seq[3U] = {MEASUREMENT_CMD, MEASUREMENT_CMD_Param1,
                                        MEASUREMENT_CMD_Param2};

/********************* Helpers Start *********************/
static aht20_status_t get_status(I2C_TypeDef *i2c, uint8_t *word) {
  if (!i2c || !word) {
    return AHT20_INVALID_ARGS;
  }

  // Get Word Status To Check For Calibration Bit
  const uint8_t STATUS_WORD_CMD = 0x71U;
  if (i2c_write(i2c, DEVICE_ADDR, &STATUS_WORD_CMD, 1U) != I2C_OK) {
    return AHT20_I2C_FAILED;
  }

  if (i2c_read(i2c, DEVICE_ADDR, word, 1U) != I2C_OK) {
    return AHT20_I2C_FAILED;
  }

  return AHT20_OK;
}

static aht20_status_t aht20_read(I2C_TypeDef *i2c, uint8_t *buf,
                                 const size_t len) {
  if (!i2c || !buf) {
    return AHT20_INVALID_ARGS;
  }

  // Send Measurement Sequence
  if (i2c_write(i2c, DEVICE_ADDR, measure_seq, sizeof(measure_seq)) != I2C_OK) {
    return AHT20_I2C_FAILED;
  }

  delay_ms(80);

  // Get Current Status
  uint8_t status_word = 0x00;
  if (get_status(i2c, &status_word) != AHT20_OK) {
    return AHT20_FAILED;
  }


  // Get Measure Data
  size_t measure_attempts = 0;
  while (status_word & MEASURE_BUSY_Msk) {
    if (measure_attempts == 5) {
      return AHT20_TIMEDOUT;
    }

    // Get Updated Status
    if (get_status(i2c, &status_word) != AHT20_OK) {
      return AHT20_FAILED;
    }

    // If still busy, wait a short time before polling again (don't re-send
    // measure_seq)
    if (status_word & MEASURE_BUSY_Msk) {
      delay_ms(10);
      measure_attempts++;
    }
  }

  // Get Measurement Bytes
  if (i2c_read(i2c, DEVICE_ADDR, buf, len) != I2C_OK) {
    return AHT20_I2C_FAILED;
  }

  return AHT20_OK;
}

/********************* Helpers End *********************/

aht20_status_t aht20_init(I2C_TypeDef *i2c) {
  if (!i2c) {
    return AHT20_INVALID_ARGS;
  }

  // Return Status
  aht20_status_t ret = AHT20_OK;

  // Wait For AHT20 To Be Ready - 20ms to reach IDLE, 40ms in IDLE
  delay_ms(60U);

  // Get Current Sensor Status
  uint8_t status_word = 0x00;
  if ((ret = get_status(i2c, &status_word)) != AHT20_OK) {
    return ret;
  }

  // Initialize AHT20 (if needed)
  size_t init_attempts = 0;
  while (!(status_word & CALIB_EN_Msk)) {
    if (init_attempts == 5) {
      return AHT20_TIMEDOUT;
    }

    // Send Initialization Sequence
    if (i2c_write(i2c, DEVICE_ADDR, init_seq, sizeof(init_seq)) != I2C_OK) {
      return AHT20_I2C_FAILED;
    }
    delay_ms(10);

    // Receive New Status Word
    if ((ret = get_status(i2c, &status_word)) != AHT20_OK) {
      return ret;
    }

    init_attempts++;
  }

  // Status is Okay
  return ret;
}

aht20_status_t aht20_get_temp_C(I2C_TypeDef *i2c, float *temp) {
  if (!i2c || !temp) {
    return AHT20_INVALID_ARGS;
  }

  // Get Raw Data Bytes
  uint8_t data[7];
  if (aht20_read(i2c, data, sizeof(data)) != AHT20_OK) {
    return AHT20_FAILED;
  }

  // Calculate Temperature
  // T(C) = (S_T/(2^20)) * (200-50)
  uint32_t st =
      (((data[3] & 0x0FU) << 16U) | (data[4] << 8U) | (data[5] << 0U));
  *temp = (((float)st / (float)(1U << 20U)) * 200.0f) - 50.0f;
  return AHT20_OK;
}

aht20_status_t aht20_get_humidity(I2C_TypeDef *i2c, float *humidity) {
  if (!i2c || !humidity) {
    return AHT20_INVALID_ARGS;
  }

  // Get Raw Data Bytes
  uint8_t data[7];
  if (aht20_read(i2c, data, sizeof(data)) != AHT20_OK) {
    return AHT20_FAILED;
  }

  // Calculate Humidity
  // RH[%] = (S_RH/(2^20)) * 100%
  uint32_t s_rh = ((data[1] << 12U) | (data[2] << 4U) | ((data[3] & 0xF0U) >> 4U));
  *humidity = ((float)s_rh / (float)(1U << 20U)) * 100.0f;
  return AHT20_OK;
}

aht20_status_t aht20_get_temp_humidity(I2C_TypeDef *i2c, float *temp,
                                       float *humidity) {
  if (!i2c || !temp || !humidity) {
    return AHT20_INVALID_ARGS;
  }

  // Get Raw Data Bytes
  uint8_t data[7];
  if (aht20_read(i2c, data, sizeof(data)) != AHT20_OK) {
    return AHT20_FAILED;
  }

  // Calculate Temperature
  // T(C) = (S_T/(2^20)) * (200-50)
  uint32_t st =
      (((data[3] & 0x0FU) << 16U) | (data[4] << 8U) | (data[5] << 0U));
  *temp = (((float)st / (float)(1U << 20U)) * 200.0f) - 50.0f;

  // Calculate Humidity
  // RH[%] = (S_RH/(2^20)) * 100%
  uint32_t s_rh = ((data[1] << 12U) | (data[2] << 4U) | ((data[3] & 0xF0U) >> 4U));
  *humidity = ((float)s_rh / (float)(1U << 20U)) * 100.0f;
  return AHT20_OK;
}

aht20_status_t aht20_soft_reset(I2C_TypeDef *i2c) {
  if (!i2c) {
    return AHT20_INVALID_ARGS;
  }

  // Write Software Reset Command
  uint8_t soft_reset_cmd = 0xBAU;
  if (i2c_write(i2c, DEVICE_ADDR, &soft_reset_cmd, 1U) != I2C_OK) {
    return AHT20_FAILED;
  }

  delay_ms(20);
  return AHT20_OK;
}