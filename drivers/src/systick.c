/* Driver Header */
#include "systick.h"

// Systick Register Base
#define SYSTICK_BASE 0xE000E010U
#define MAX_RELOAD_VAL 0x00FFFFFFUL

/* STK_CTRL */
#define STK_CTRL_BASE (*(volatile uint32_t *)(SYSTICK_BASE + 0x00U))
#define STK_CTRL_ENABLE_Pos (0x0U)
#define STK_CTRL_ENABLE_Msk (0x1UL << STK_CTRL_ENABLE_Pos)
#define STK_CTRL_TICKINT_Pos (0x1U)
#define STK_CTRL_TICKINT_Msk (0x1UL << STK_CTRL_TICKINT_Pos)
#define STK_CTRL_CLKSOURCE_Pos (0x2U)
#define STK_CTRL_CLKSOURCE_Msk (0x1UL << STK_CTRL_CLKSOURCE_Pos)
#define STK_CTRL_COUNTFLAG_Pos (0x10U)
#define STK_CTRL_COUNTFLAG_Msk (0x1UL << STK_CTRL_COUNTFLAG_Pos)

/* STK_LOAD */
#define STK_LOAD_BASE (*(volatile uint32_t *)(SYSTICK_BASE + 0x04U))
#define STK_LOAD_RELOAD_Pos (0x0U)
#define STK_LOAD_RELOAD_Msk (MAX_RELOAD_VAL << STK_LOAD_RELOAD_Pos)

/* STK_VAL */
#define STK_VAL_BASE (*(volatile uint32_t *)(SYSTICK_BASE + 0x08U))
#define STK_VAL_CURRENT_Pos (0x0U)
#define STK_VAL_CURRENT_Msk (MAX_RELOAD_VAL << STK_VAL_CURRENT_Pos)

/* STK_CALIB */
#define STK_CALIB_BASE (*(volatile uint32_t *)(SYSTICK_BASE + 0x0CU))
#define STK_CALIB_TENMS_Pos (0x0U)
#define STK_CALIB_TENMS_Msk (MAX_RELOAD_VAL << STK_CALIB_TENMS_Pos)
#define STK_CALIB_SKEW_Pos (0x1EL)
#define STK_CALIB_SKEW_Msk (0x1UL << STK_CALIB_SKEW_Pos)
#define STK_CALIB_NOREF_Pos (0x1FL)
#define STK_CALIB_NOREF_Msk (0x1UL << STK_CALIB_NOREF_Pos)

// Global Ticks
static volatile uint32_t ticks = 0;
void systick_handler(void) {
  ticks++;
}

void systick_init(uint32_t clk_freq_mhz, uint32_t tick_ms) {
  // Sequence According to Programming Manual:
  // 1. Program reload value (STK_LOAD)
  // 2. Clear current value (STK_VAL)
  // 3. Program control and status register (STK_CTRL)

  // Ensure Counter is Disabled
  STK_CTRL_BASE &= ~STK_CTRL_ENABLE_Msk;

  // Program Reload Value
  // RELOAD = N - 1
  // N = T_sys * fclk
  uint32_t N = (clk_freq_mhz * tick_ms * 1000U);
  if (tick_ms == 0 || N > MAX_RELOAD_VAL) {
    return;
  }
  STK_LOAD_BASE = N-1U;
  
  // Clear Current Value
  STK_VAL_BASE &= 0x0U; // any write clears CURRENT & COUNTFLAG of STK_CTRL

  // Program Control & Status
  STK_CTRL_BASE = (STK_CTRL_CLKSOURCE_Msk| STK_CTRL_TICKINT_Msk);

  // Enable Counter
  STK_CTRL_BASE |= STK_CTRL_ENABLE_Msk;
}

uint32_t systick_get_ticks(void) {
  return ticks;
}
