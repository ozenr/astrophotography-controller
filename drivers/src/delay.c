/* Module Header */
#include "delay.h"

/* External Headers */
#include "systick.h"

void delay_ms(uint32_t ms) {
  if (ms == 0) {
    return;
  }
  
  uint32_t start = systick_get_ticks();
  while ((systick_get_ticks() - start) < ms) {

  }
}
