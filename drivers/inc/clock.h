#ifndef CLOCK_H
#define CLOCK_H

typedef struct {
  uint32_t sysclk_hz;
  uint32_t ahb1_hz;
  uint32_t ahb2_hz;
  uint32_t apb1_hz;
  uint32_t apb2_hz;
} clock_info_t;

void clock_init_84mhz_hes(void);
clock_info_t clock_get_info(void);

#endif