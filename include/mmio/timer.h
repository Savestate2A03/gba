#ifndef MMIO_TIMER_H
#define MMIO_TIMER_H

/* Reference: https://gbadev.net/gbadoc/registers.html#timer-registers */

#include "types.h"
#include "static_assert.h"
#include "macros.h"

// 0x04000100 - 0x0400010E (Timer Registers)

typedef enum : reg {
  TIMER_FREQ_EVERY_CYCLE       = 0b00,
  TIMER_FREQ_EVERY_64_CYCLES   = 0b01,
  TIMER_FREQ_EVERY_256_CYCLES  = 0b10,
  TIMER_FREQ_EVERY_1024_CYCLES = 0b11,
} timer_freq_t;

/* 0x04000102 - REG_TM0CNT (Timer 0 Control).
 * 0x04000106 - REG_TM1CNT (Timer 1 Control).
 * 0x0400010A - REG_TM2CNT (Timer 2 Control).
 * 0x0400010E - REG_TM3CNT (Timer 3 Control).
 * Link: https://gbadev.net/gbadoc/registers.html#REG_TMCNT */
typedef struct {
  timer_freq_t freq : 2;
  reg cascade       : 1; // unused on timer 0
  padding(3);
  reg overflow_ir   : 1;
  reg enable        : 1;
  padding(8);
} __attribute__((packed)) reg_tmcnt_t;

_STATIC_ASSERT_SIZE_BITS(reg_tmcnt_t, 16);

typedef struct {
  reg data : 16;
  reg_tmcnt_t cnt;
} __attribute__((packed)) reg_tm_t;

_STATIC_ASSERT_SIZE_BITS(reg_tm_t, 32);

typedef struct {
  union {
    struct {
  /* 0x04000100 */ reg_tm_t tm0;
  /* 0x04000104 */ reg_tm_t tm1;
  /* 0x04000108 */ reg_tm_t tm2;
  /* 0x0400010C */ reg_tm_t tm3;
    } __attribute__((packed));
    reg_tm_t tm[4];
  };
} __attribute__((packed)) mmio_timer_t;

_STATIC_ASSERT_SIZE_BYTES(mmio_timer_t, 0x10);

extern volatile mmio_timer_t GBA_MMIO_TIMER;

#endif // MMIO_TIMER_H