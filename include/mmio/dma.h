#ifndef MMIO_DMA_H
#define MMIO_DMA_H

/* Reference: https://gbadev.net/gbadoc/registers.html#dma-source-registers */

#include "types.h"
#include "static_assert.h"
#include "macros.h"

// 0x040000B0 - 0x040000DE (DMA Registers)

typedef enum : reg {
  ADDR_INC_AFTER_EACH    = 0b00,
  ADDR_DEC_AFTER_EACH    = 0b01,
  ADDR_LEAVE_UNCHANGED   = 0b10,
  ADDR_INC_WO_AFTER_EACH = 0b11, // illegal when applied to source address
} dma_addr_inc_t;

typedef enum : reg {
  DMA_SIZE_32_BIT = 0b0, // words
  DMA_SIZE_16_BIT = 0b1, // half-words
} dma_size_t;

typedef enum : reg {
  TRANSFER_IMMEDIATELY               = 0b00,
  TRANSFER_ON_VBLANK                 = 0b01,
  TRANSFER_ON_HBLANK                 = 0b10,
  TRANSFER_DMA1_REPEAT_ON_FIFO_EMPTY = 0b11,
  TRANSFER_DMA2_REPEAT_ON_FIFO_EMPTY = 0b11,
  TRANSFER_DMA3_ON_RENDER_LINE_START = 0b11,
} dma_start_mode_t;

/* 0x040000B0 - REG_DMA0SAD (DMA0 Source Address) (Write Only).
 * Link: https://gbadev.net/gbadoc/registers.html#REG_DMA0SAD */
typedef struct {
  writeonly32 src : 27;
  padding(5);
} __attribute__((packed)) reg_dma0sad_t;

_STATIC_ASSERT_SIZE_BITS(reg_dma0sad_t, 32);

/* 0x040000BC - REG_DMA1SAD (DMA1 Source Address) (Write Only).
 * 0x040000C8 - REG_DMA2SAD (DMA2 Source Address) (Write Only).
 * 0x040000D4 - REG_DMA3SAD (DMA3 Source Address) (Write Only).
 * Link: https://gbadev.net/gbadoc/registers.html#REG_DMA1SAD */
typedef struct {
  writeonly32 src : 28;
  padding(4);
} __attribute__((packed)) reg_dma1sad_t;
// shared bit-field layouts
typedef reg_dma1sad_t reg_dma2sad_t; 
typedef reg_dma1sad_t reg_dma3sad_t;

_STATIC_ASSERT_SIZE_BITS(reg_dma1sad_t, 32);
_STATIC_ASSERT_SIZE_BITS(reg_dma2sad_t, 32);
_STATIC_ASSERT_SIZE_BITS(reg_dma3sad_t, 32);

/* 0x040000B4 - REG_DMA0DAD (DMA0 Destination Address) (Write Only).
 * 0x040000C0 - REG_DMA1DAD (DMA1 Destination Address) (Write Only).
 * 0x040000CC - REG_DMA2DAD (DMA2 Destination Address) (Write Only).
 * Link: https://gbadev.net/gbadoc/registers.html#REG_DMA0DAD */
typedef struct {
  writeonly32 dst : 27;
  padding(5);
} __attribute__((packed)) reg_dma0dad_t;
// shared bit-field layouts
typedef reg_dma0dad_t reg_dma1dad_t; 
typedef reg_dma0dad_t reg_dma2dad_t;

_STATIC_ASSERT_SIZE_BITS(reg_dma0dad_t, 32);
_STATIC_ASSERT_SIZE_BITS(reg_dma1dad_t, 32);
_STATIC_ASSERT_SIZE_BITS(reg_dma2dad_t, 32);

/* 0x040000D8 - REG_DMA3DAD (DMA3 Destination Address) (Write Only).
 * Link: https://gbadev.net/gbadoc/registers.html#REG_DMA3DAD */
typedef struct {
  writeonly32 dst : 28;
  padding(4);
} __attribute__((packed)) reg_dma3dad_t;

_STATIC_ASSERT_SIZE_BITS(reg_dma3dad_t, 32);

/* 0x040000B8 - REG_DMA0CNT_L (DMA0 Count Register).
 * 0x040000C4 - REG_DMA1CNT_L (DMA1 Count Register).
 * 0x040000D0 - REG_DMA2CNT_L (DMA2 Count Register).
 * 0x040000DC - REG_DMA3CNT_L (DMA3 Count Register).
 * Link: https://gbadev.net/gbadoc/registers.html#REG_DMA0CNT_L */
typedef struct {
  reg count : 14;
  padding(2);
} __attribute__((packed)) reg_dmacnt_l_t;

_STATIC_ASSERT_SIZE_BITS(reg_dmacnt_l_t, 16);

/* 0x040000BA - REG_DMA0CNT_H (DMA0 Control Register).
 * 0x040000C6 - REG_DMA1CNT_H (DMA1 Control Register).
 * 0x040000D2 - REG_DMA2CNT_H (DMA2 Control Register).
 * 0x040000DE - REG_DMA3CNT_H (DMA3 Control Register).
 * Link: https://gbadev.net/gbadoc/registers.html#REG_DMA0CNT_H */
typedef struct {
  padding(5);
  dma_addr_inc_t dst_addr_inc : 2;
  dma_addr_inc_t src_addr_inc : 2;
  reg repeat                  : 1;
  dma_size_t size             : 1;
  readonly unknown            : 1;
  dma_start_mode_t start_mode : 2;
  reg irq                     : 1;
  reg enable                  : 1;
} __attribute__((packed)) reg_dmacnt_h_t;

_STATIC_ASSERT_SIZE_BITS(reg_dmacnt_h_t, 16);

typedef struct {
  reg_dmacnt_l_t lo;
  reg_dmacnt_h_t hi;
} __attribute__((packed)) reg_dmacnt_t;
// to make the dma struct consistent in types
typedef reg_dmacnt_t reg_dma0cnt_t; 
typedef reg_dmacnt_t reg_dma1cnt_t;
typedef reg_dmacnt_t reg_dma2cnt_t; 
typedef reg_dmacnt_t reg_dma3cnt_t;

_STATIC_ASSERT_SIZE_BITS(reg_dmacnt_t, 32);
_STATIC_ASSERT_SIZE_BITS(reg_dma0cnt_t, 32);
_STATIC_ASSERT_SIZE_BITS(reg_dma1cnt_t, 32);
_STATIC_ASSERT_SIZE_BITS(reg_dma2cnt_t, 32);
_STATIC_ASSERT_SIZE_BITS(reg_dma3cnt_t, 32);

typedef struct {
  /* 0x040000B0 */ reg_dma0sad_t dma0sad;
  /* 0x040000B4 */ reg_dma0dad_t dma0dad;
  /* 0x040000B8 */ reg_dma0cnt_t dma0cnt;
  /* 0x040000BC */ reg_dma1sad_t dma1sad;
  /* 0x040000C0 */ reg_dma1dad_t dma1dad;
  /* 0x040000C4 */ reg_dma1cnt_t dma1cnt;
  /* 0x040000C8 */ reg_dma2sad_t dma2sad;
  /* 0x040000CC */ reg_dma2dad_t dma2dad;
  /* 0x040000D0 */ reg_dma2cnt_t dma2cnt;
  /* 0x040000D4 */ reg_dma3sad_t dma3sad;
  /* 0x040000D8 */ reg_dma3dad_t dma3dad;
  /* 0x040000DC */ reg_dma3cnt_t dma3cnt;
} __attribute__((packed)) mmio_dma_t;

_STATIC_ASSERT_SIZE_BYTES(mmio_dma_t, 0x30);

extern volatile mmio_dma_t GBA_MMIO_DMA;

#endif // MMIO_DMA_H