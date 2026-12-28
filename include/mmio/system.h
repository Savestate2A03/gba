#ifndef MMIO_SYSTEM_H
#define MMIO_SYSTEM_H

/* Reference: https://gbadev.net/gbadoc/registers.html#REG_HALTCNT */

#include "types.h"
#include "static_assert.h"

// 0x04000300 (System Register)

/* 0x04000300 - REG_HALTCNT.
 * Link: https://gbadev.net/gbadoc/registers.html#REG_HALTCNT */
typedef struct {
  reg unk_0 : 1;
  reg unk_1 : 1;
  reg unk_2 : 1;
  reg unk_3 : 1;
  reg unk_4 : 1;
  reg unk_5 : 1;
  reg unk_6 : 1;
  reg unk_7 : 1;
  reg unk_8 : 1;
  reg unk_9 : 1;
  reg unk_a : 1;
  reg unk_b : 1;
  reg unk_c : 1;
  reg unk_d : 1;
  reg mode  : 1;
  reg pd    : 1;
} __attribute__((packed)) reg_haltcnt_t;

_STATIC_ASSERT_SIZE_BITS(reg_haltcnt_t, 16);

typedef struct {
  // very little is known about this register
  /* 0x04000300 */ reg_haltcnt_t haltcnt;
} __attribute__((packed)) mmio_system_t;

_STATIC_ASSERT_SIZE_BYTES(mmio_system_t, 0x2);

extern volatile mmio_system_t GBA_MMIO_SYSTEM;

#endif // MMIO_SYSTEM_H