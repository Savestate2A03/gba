#ifndef MMIO_KEYPAD_H
#define MMIO_KEYPAD_H

/* Reference: https://gbadev.net/gbadoc/registers.html#keypad-input-and-control-registers */

#include "types.h"
#include "static_assert.h"
#include "macros.h"

// 0x04000130 - 0x04000132 (Keypad Input and Control Registers)

typedef enum : readonly {
  BTN_ON  = 0b0,
  BTN_OFF = 0b1,
} btn_t;

typedef enum : reg {
  BTN_IRQ_DISABLE = 0b0,
  BTN_IRQ_ENABLE  = 0b1,  
} btn_irq_t;

typedef enum : reg {
  BTN_IRQ_TYPE_ANY = 0b0,
  BTN_IRQ_TYPE_SET = 0b1,
} btn_irq_type_t;

/* 0x04000130 - REG_KEYINPUT (The input register) (Read Only).
 * Link: https://gbadev.net/gbadoc/registers.html#REG_KEYINPUT */
typedef struct {
  btn_t a      : 1;
  btn_t b      : 1;
  btn_t select : 1;
  btn_t start  : 1;
  btn_t right  : 1;
  btn_t left   : 1;
  btn_t up     : 1;
  btn_t down   : 1;
  btn_t r      : 1;
  btn_t l      : 1;
  padding(6);
} __attribute__((packed)) reg_keyinput_t;

_STATIC_ASSERT_SIZE_BITS(reg_keyinput_t, 16);

/* 0x04000132 - REG_KEYCNT (Key Control Register).
 * Link: https://gbadev.net/gbadoc/registers.html#REG_KEYCNT */
typedef struct {
  btn_irq_t a      : 1;
  btn_irq_t b      : 1;
  btn_irq_t select : 1;
  btn_irq_t start  : 1;
  btn_irq_t right  : 1;
  btn_irq_t left   : 1;
  btn_irq_t up     : 1;
  btn_irq_t down   : 1;
  btn_irq_t r      : 1;
  btn_irq_t l      : 1;
  padding(4);
  reg irq_enable          : 1;
  btn_irq_type_t irq_type : 1;
} __attribute__((packed)) reg_keycnt_t;

_STATIC_ASSERT_SIZE_BITS(reg_keycnt_t, 16);

typedef struct {
  /* 0x04000130 */ reg_keyinput_t keyinput;
  /* 0x04000132 */ reg_keycnt_t keycnt;
} __attribute__((packed)) mmio_keypad_t;

_STATIC_ASSERT_SIZE_BYTES(mmio_keypad_t, 0x4);

extern volatile mmio_keypad_t GBA_MMIO_KEYPAD;

#endif // MMIO_KEYPAD_H