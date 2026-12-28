#ifndef RAM_H
#define RAM_H

#include "types.h"
#include "macros.h"

/* 0x05000000 - 0x050003FF (Palette RAM)
 * Link: https://gbadev.net/gbadoc/memory.html#palette-ram */

typedef struct {
  u16 r : 5;
  u16 g : 5;
  u16 b : 5;
  padding(1);
} __attribute__((aligned(2), packed)) color_fmt_t;

_STATIC_ASSERT_SIZE_BITS(color_fmt_t, 16);

typedef struct {
  union {
    struct {
      color_fmt_t bg[0x100];
      color_fmt_t sprite[0x100];
    } __attribute__((aligned(4), packed)) p256;
    struct {
      color_fmt_t bg[0x10][0x10];
      color_fmt_t sprite[0x10][0x10];
    } __attribute__((aligned(4), packed)) p16;
  };
} __attribute__((aligned(4), packed)) pram_t;

_STATIC_ASSERT_SIZE_BYTES(pram_t, 0x400);

extern volatile pram_t GBA_PRAM;

/* 0x06000000 - 0x06017FFF (VRAM)
 * Link: https://gbadev.net/gbadoc/memory.html#vram */

typedef struct {
  union {
    u32 d32[8];
    u8 d8[32];
    struct {
      u8 p0:4, p1:4, p2:4, p3:4, p4:4, p5:4, p6:4, p7:4;
    } __attribute__((aligned(1), packed)) line[8];
    struct {
      u8 _00:4, _01:4, _02:4, _03:4, _04:4, _05:4, _06:4, _07:4;
      u8 _08:4, _09:4, _0a:4, _0b:4, _0c:4, _0d:4, _0e:4, _0f:4;
      u8 _10:4, _11:4, _12:4, _13:4, _14:4, _15:4, _16:4, _17:4;
      u8 _18:4, _19:4, _1a:4, _1b:4, _1c:4, _1d:4, _1e:4, _1f:4;
      u8 _20:4, _21:4, _22:4, _23:4, _24:4, _25:4, _26:4, _27:4;
      u8 _28:4, _29:4, _2a:4, _2b:4, _2c:4, _2d:4, _2e:4, _2f:4;
      u8 _30:4, _31:4, _32:4, _33:4, _34:4, _35:4, _36:4, _37:4;
      u8 _38:4, _39:4, _3a:4, _3b:4, _3c:4, _3d:4, _3e:4, _3f:4;
    } __attribute__((aligned(1), packed)) px;
  };
} __attribute__((aligned(1), packed)) tile_t;

_STATIC_ASSERT_SIZE_BYTES(tile_t, 32);

typedef struct {
  tile_t tile[512];
} __attribute__((aligned(4), packed)) tile_data_block_t;

_STATIC_ASSERT_SIZE_BYTES(tile_data_block_t, 0x4000);

typedef struct {
  u16 tile    : 10;
  u16 hflip   : 1;
  u16 vflip   : 1;
  u16 palette : 4;
} __attribute__((aligned(1), packed)) tile_map_t;

_STATIC_ASSERT_SIZE_BITS(tile_map_t, 16);

typedef struct {
  union {
    u8 m0[0x18000]; // raw data accessors
    u8 m1[0x18000]; // raw data accessors
    u8 m2[0x18000]; // raw data accessors
    struct {
      // Standard 16-bit bitmapped (non-paletted) 240x160 mode.
      // This allows the full color range to be displayed at once.
      // Page swapping is not possible due to the memory footprint size.
      /* 0x06000000 */ color_fmt_t px[0x9600];
      /* 0x06012C00 */ padding_bytes(0x5400);
    } __attribute__((aligned(4), packed)) m3; // mode 3: 16-bit bitmap @ 240x160
    struct {
      // Swapping the map and drawing in the one that isn’t displayed
      // allows for page flipping techniques to be used. The palette
      // used is 256 16-bit color entries.
      /* 0x06000000 */ u8 a[0x9600]; // Framebuffer A (Bit 4 of REG_DISPCNT)
      /* 0x06009600 */ padding_bytes(0xA00);
      /* 0x0600A000 */ u8 b[0x9600]; // Framebuffer B (Bit 4 of REG_DISPCNT)
      /* 0x06013600 */ padding_bytes(0x4A00);
    } __attribute__((aligned(4), packed)) m4; // Mode 4: 8-bit paletted bitmap @ 240x160
    struct {
      // Can be shifted using the rotation and scaling registers for BG2
      /* 0x06000000 */ color_fmt_t a[0x5000]; // Framebuffer A (bit 3 of REG_DISPCNT)
      /* 0x0600A000 */ color_fmt_t b[0x5000]; // Framebuffer B (bit 3 of REG_DISPCNT)
      /* 0x06014000 */ padding_bytes(0x4000);
    } __attribute__((aligned(4), packed)) m5; // Mode 5: 16-bit bitmap @ 160x128
  };
} __attribute__((aligned(4), packed)) vram_t;

_STATIC_ASSERT_SIZE_BYTES(vram_t, 0x18000);

extern volatile vram_t GBA_VRAM;

/* 0x07000000 - 0x070003FF (VRAM)
 * Link: https://gbadev.net/gbadoc/memory.html#oam */

typedef enum {
  SPRITE_SIZE_SINGLE = 0b0,
  SPRITE_SIZE_DOUBLE = 0b1,
} sprite_size_t;

typedef enum {
  SPRITE_TRANS_NORMAL  = 0b00,
  SPRITE_TRANS_SEMI    = 0b01,
  SPRITE_TRANS_OBJ_WIN = 0b10,
  SPRITE_TRANS_ILLEGAL = 0b11,
} sprite_trans_t;

typedef enum {
  SPRITE_COLOR_256 = 0b0,
  SPRITE_COLOR_16  = 0b1,
} sprite_color_t;

// todo...

typedef struct {

} __attribute__((aligned(8), packed)) oam_t;

// _STATIC_ASSERT_SIZE_BYTES(vram_t, 0x400);

extern volatile oam_t GBA_OAM;

#endif // RAM_H