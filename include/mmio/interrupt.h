#ifndef MMIO_INTERRUPT_H
#define MMIO_INTERRUPT_H

/* Reference: https://gbadev.net/gbadoc/registers.html#interrupt-registers */

#include "types.h"
#include "static_assert.h"
#include "macros.h"

// 0x04000200 - 0x04000208 (Interrupt Registers)

typedef enum : reg {
  SRAM_WAIT_4_CYCLES = 0b00,
  SRAM_WAIT_3_CYCLES = 0b01,
  SRAM_WAIT_2_CYCLES = 0b10,
  SRAM_WAIT_8_CYCLES = 0b11,
} sram_wait_t;

typedef enum : reg {
  BANK_08_WAIT_4_CYCLES = 0b00,
  BANK_08_WAIT_3_CYCLES = 0b01,
  BANK_08_WAIT_2_CYCLES = 0b10,
  BANK_08_WAIT_8_CYCLES = 0b11,
} bank_08_init_wait_t;

typedef enum : reg {
  BANK_08_SUBQ_WAIT_2_CYCLES = 0b0,
  BANK_08_SUBQ_WAIT_1_CYCLE  = 0b1,
} bank_08_subq_wait_t;

typedef enum : reg {
  BANK_0A_WAIT_4_CYCLES = 0b00,
  BANK_0A_WAIT_3_CYCLES = 0b01,
  BANK_0A_WAIT_2_CYCLES = 0b10,
  BANK_0A_WAIT_8_CYCLES = 0b11,
} bank_0a_init_wait_t;

typedef enum : reg {
  BANK_0A_SUBQ_WAIT_4_CYCLES = 0b0,
  BANK_0A_SUBQ_WAIT_1_CYCLE  = 0b1,
} bank_0a_subq_wait_t;

typedef enum : reg {
  BANK_0C_WAIT_4_CYCLES = 0b00,
  BANK_0C_WAIT_3_CYCLES = 0b01,
  BANK_0C_WAIT_2_CYCLES = 0b10,
  BANK_0C_WAIT_8_CYCLES = 0b11,
} bank_0c_init_wait_t;

typedef enum : reg {
  BANK_0C_SUBQ_WAIT_8_CYCLES = 0b0,
  BANK_0C_SUBQ_WAIT_1_CYCLE  = 0b1,
} bank_0c_subq_wait_t;

typedef enum : readonly {
  CART_CLOCK_FIXED_LO = 0b00,
  CART_CLOCK_4_MHZ    = 0b01,
  CART_CLOCK_8_MHZ    = 0b10,
  CART_CLOCK_16_MHZ   = 0b11,
} cart_clock_t;

typedef enum : reg {
  PREFETCH_DISABLE = 0b0, // save battery power
  PREFETCH_ENABLE  = 0b1,
} prefetch_t;

typedef enum : readonly {
  GAMEPAK_AGB_MULTIPLEXED_BUS = 0b0,
  GAMEPAK_DMG_CGB_BUS         = 0b1,
} gamepak_type_t;

typedef enum : reg {
  INTERRUPT_MASTER_DISABLE = 0b0,
  INTERRUPT_MASTER_ENABLE = 0b1,
} ime_t;

/* 0x04000200 - REG_IE (Interrupt Enable Register).
 * 0x04000202 - REG_IF (Interrupt Flags Regster).
 * Link: https://gbadev.net/gbadoc/registers.html#REG_IE */
typedef struct {
  reg vblank : 1;
  reg hblank : 1;
  reg vcount : 1;
  reg timer0 : 1;
  reg timer1 : 1;
  reg timer2 : 1;
  reg timer3 : 1;
  reg serial : 1;
  reg dma0   : 1;
  reg dma1   : 1;
  reg dma2   : 1;
  reg dma3   : 1;
  reg key    : 1;
  reg cart   : 1;
  padding(2);
} __attribute__((packed)) reg_ir_t;

_STATIC_ASSERT_SIZE_BITS(reg_ir_t, 16);

/* 0x04000204 - REG_WAITCNT (Wait State Control).
 * Link: https://gbadev.net/gbadoc/registers.html#REG_WAITCNT */
typedef struct {
  sram_wait_t sram                 : 2;
  bank_08_init_wait_t bank_08_init : 2;
  bank_08_subq_wait_t bank_08_subq : 1;
  bank_0a_init_wait_t bank_0a_init : 2;
  bank_0a_subq_wait_t bank_0a_subq : 1;
  bank_0c_init_wait_t bank_0c_init : 2;
  bank_0c_subq_wait_t bank_0c_subq : 1;
  cart_clock_t cart_clock          : 2; // don't touch
  padding(1);
  prefetch_t prefetch              : 1;
  gamepak_type_t gamepak           : 1;
} __attribute__((packed)) reg_waitcnt_t;

_STATIC_ASSERT_SIZE_BITS(reg_waitcnt_t, 16);

/* 0x04000208 - REG_IME (Interrupt Master Enable).
 * Link: https://gbadev.net/gbadoc/registers.html#REG_IME */
typedef struct {
  ime_t ime : 1;
  padding(15);
} __attribute__((packed)) reg_ime_t;

_STATIC_ASSERT_SIZE_BITS(reg_waitcnt_t, 16);

typedef struct {
  // mask which interrupts are enabled/disabled
  /* 0x04000200 */ reg_ir_t ire;

  // when an interrupt service routine gets called,
  // check these flags to determine what called it.
  // to keep yourself from servicing the wrong interrupt
  // later, reset the flag(s) to 0 by writing a 1
  /* 0x04000202 */ reg_ir_t irf;

  // use this register to control wait state settings
  // and the prefetch buffer for ROM and SRAM
  /* 0x04000204 */ reg_waitcnt_t waitcnt;

  /* 0x04000206 */ padding_bytes(2);

  // when off, all interrupts are disabled
  /* 0x04000208 */ reg_ime_t irme;
} __attribute__((packed)) mmio_ir_t;

_STATIC_ASSERT_SIZE_BYTES(mmio_ir_t, 0xA);

extern volatile mmio_ir_t GBA_MMIO_IR;

#endif // MMIO_INTERRUPT_H