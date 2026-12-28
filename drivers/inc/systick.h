#ifndef SYSTICK_H
#define SYSTICK_H

/* Standard Libraries */
#include <stdint.h>
#include <stddef.h>

void systick_handler(void);
void systick_init(uint32_t clk_freq_mhz, uint32_t tick_ms);
uint32_t systick_get_ticks(void);

#endif