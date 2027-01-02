// Standard Libraries
#include <stdint.h>

/* Drivers */
#include "aht20.h"
#include "delay.h"
#include "i2c.h"
#include "systick.h"
#include "uart.h"

// STM32 Header
#include "stm32f4xx.h"

#define DBG_PIN GPIO_ODR_OD5 // 5U GPIO_ODR_OD5 // pin 5

void clock_init(void);

static void dbg_led(uint32_t pin) {
  // Enable GPIOA Clock
  RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;

  // Clear and Set GPIOA PIN 5
  GPIOA->MODER &= ~GPIO_MODER_MODER5;
  GPIOA->MODER |= GPIO_MODER_MODER5_0;

  // Get Output
  int ms = 0;
  while (ms < 5000) {
    GPIOA->ODR ^= pin;
    ms++;
    delay_ms(1);
  }
}

volatile uint32_t ticks;
int main(void) {
  clock_init();
  
  // do two dummy reads for stm32f4 errata
  volatile uint32_t dummy_read;
  (void)(dummy_read = RCC->AHB1ENR);
  (void)(dummy_read = RCC->AHB1ENR);

  systick_init(84U, 1U);

  // UART CFG
  const gpio_pin_t rx_pin = {GPIOA, 10U, GPIO_AF7};
  const gpio_pin_t tx_pin = {GPIOA, 9U, GPIO_AF7};
  const uart_config_t uart_cfg = {
      tx_pin,         rx_pin,           84000000U,      false,
      UART_BAUD_9600, UART_PARITY_NONE, UART_1_STOP_BIT};

  // // Initialize UART
  // if (uart_init(USART1, &uart_cfg) != UART_OK) {
  //   dbg_led(DBG_PIN);
  // }

  // I2C CFG
  const gpio_pin_t sda_pin = {GPIOB, 9U, GPIO_AF4};
  const gpio_pin_t scl_pin = {GPIOB, 8U, GPIO_AF4};
  const i2c_config_t i2c_cfg = {
      .sda = sda_pin,
      .scl = scl_pin,
      .clk_mode = I2C_SM,
      .pclk_mhz = 42,
  };

  // Initialize I2C
  if (i2c_init(I2C1, &i2c_cfg) != I2C_OK) {
    dbg_led(DBG_PIN);
  }

  // Initialize AHT20
  if (aht20_init(I2C1) != AHT20_OK) {
    dbg_led(DBG_PIN);
  }

  // Main Loop
  uint8_t la_dummy_addr = 0x67;
  // uint8_t buffer[7] = {0xAAU, 0xBBU, 0xCCU, 0xDDU, 0xEEU, 0xFFU, 0x1U};
  float temp = 0.0f;
  while (1) {
    // uart_write(USART1, tx_buffer, sizeof(tx_buffer) - 1);
    // (void)i2c_write(I2C1, la_dummy_addr, buffer, 7U);
    if (aht20_get_temp_C(I2C1, &temp) != AHT20_OK) {
      dbg_led(DBG_PIN);
    }

    delay_ms(1000);
  }

  return 0;
}

// Clock Configuration
void clock_init() {
  RCC->APB1ENR |= RCC_APB1ENR_PWREN;
  volatile uint32_t dummy;
  dummy = RCC->APB1ENR;
  dummy = RCC->APB1ENR;

  // Set Voltage Scale to 2
  PWR->CR &= ~PWR_CR_VOS;
  PWR->CR |= PWR_CR_VOS_1;

  // Configure Flash Controller to Integrate Latency
  //  caused by increasing frequency of system clock
  //  60 < HCLK <= 84 -> for 2.7V - 3.6V according to STM32 reference manual
  FLASH->ACR &= ~FLASH_ACR_LATENCY;
  FLASH->ACR |= FLASH_ACR_LATENCY_2WS;

  // Configure PLL with HSE
  RCC->PLLCFGR |= RCC_PLLCFGR_PLLSRC;
  RCC->CR |= RCC_CR_HSEBYP;
  RCC->CR |= RCC_CR_HSEON;

  // Wait for HSE Oscillator to be Ready
  while (!(RCC->CR & RCC_CR_HSERDY)) {
  }

  // Disable and Clear PLL
  RCC->CR &= ~(RCC_CR_PLLON);
  RCC->PLLCFGR &= ~(RCC_PLLCFGR_PLLM | RCC_PLLCFGR_PLLN | RCC_PLLCFGR_PLLP |
                    RCC_PLLCFGR_PLLSRC);

  // Configure PLL and APB Prescalers
  RCC->PLLCFGR |=
      ((4U << RCC_PLLCFGR_PLLM_Pos) | (168U << RCC_PLLCFGR_PLLN_Pos) |
       (1U << RCC_PLLCFGR_PLLP_Pos)) |
      RCC_PLLCFGR_PLLSRC;
  RCC->CFGR |=
      (0b100 << RCC_CFGR_PPRE1_Pos); // APB1, 0b100 = divided by 2, no need
                                     // to change prescaler for APB2

  // Enable PLL
  RCC->CR |= RCC_CR_PLLON;
  while (!(RCC->CR & RCC_CR_PLLRDY)) {
  }

  // Use PLL for System Clock
  RCC->CFGR &= ~RCC_CFGR_SW;
  RCC->CFGR |= RCC_CFGR_SW_1;
  while ((RCC->CFGR & RCC_CFGR_SWS) != RCC_CFGR_SWS_PLL) {
  }
}