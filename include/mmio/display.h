#ifndef MMIO_DISPLAY_H
#define MMIO_DISPLAY_H

/* Reference: https://gbadev.net/gbadoc/registers.html#graphics-hardware-registers */

#include "types.h"
#include "static_assert.h"
#include "macros.h"

// 0x04000000 - 0x04000054 - Graphics Hardware Registers 

typedef enum : reg {
  MODE_0 = 0b000,
  MODE_1 = 0b001,
  MODE_2 = 0b010,
  MODE_3 = 0b011,
  MODE_4 = 0b100,
  MODE_5 = 0b101,
} video_mode_t;

typedef enum : reg {
  HIGHEST = 0b00,
  HIGH    = 0b01,
  LOW     = 0b10,
  LOWEST  = 0b11,
} priority_t;

typedef enum : reg {
  TILEDATA_0000 = 0b00,
  TILEDATA_4000 = 0b01,
  TILEDATA_8000 = 0b10,
  TILEDATA_C000 = 0b11,
} tiledata_start_t;

typedef enum : reg {
  COLOR_PALLETE_256 = 0b0,
  COLOR_PALLETE_16  = 0b1,
} color_pallete_t;

typedef enum : reg {
  TEXT_TILEMAP_32_32  = 0b00,
  ROT_TILEMAP_16_16   = 0b00,
  TEXT_TILEMAP_64_32  = 0b01,
  ROT_TILEMAP_32_32   = 0b01,
  TEXT_TILEMAP_32_64  = 0b10,
  ROT_TILEMAP_64_64   = 0b10,
  TEXT_TILEMAP_64_64  = 0b11,
  ROT_TILEMAP_128_128 = 0b11,
} tilemap_size_t;

typedef enum : reg {
  BLEND_ALL_EFFECTS_OFF       = 0b00,
  BLEND_ALPHA_BLEND           = 0b01,
  BLEND_LIGHTEN_FADE_TO_WHITE = 0b10,
  BLEND_DARKEN_FADE_TO_BLACK  = 0b11,
} blend_mode_t;

/* 0x04000000 - REG_DISPCNT (The display control register).
 * Link: https://gbadev.net/gbadoc/registers.html#REG_DISPCNT */
typedef struct {
  video_mode_t mode   : 3;
  readonly gbc        : 1;
  reg bitmap_start    : 1;
  reg hblank_proc     : 1;
  reg sprite_vram_dim : 1;
  reg disp_blank      : 1;
  reg bg0             : 1;
  reg bg1             : 1;
  reg bg2             : 1;
  reg bg3             : 1;
  reg sprites         : 1;
  reg win_0           : 1;
  reg win_1           : 1;
  reg sprite_win      : 1;
} __attribute__((packed)) reg_dispcnt_t;

_STATIC_ASSERT_SIZE_BITS(reg_dispcnt_t, 16);

/* 0x04000004 - REG_DISPSTAT.
 * Link: https://gbadev.net/gbadoc/registers.html#REG_DISPSTAT */
typedef struct {
  readonly vrefresh : 1;
  readonly hrefresh : 1;
  readonly vcount   : 1;
  reg vblank_irq    : 1;
  reg hblank_irq    : 1;
  reg vcount_irq    : 1;
  padding(2);
  reg vcount_line   : 8;
} __attribute__((packed)) reg_dispstat_t;

_STATIC_ASSERT_SIZE_BITS(reg_dispstat_t, 16);

/* 0x04000006 - LCY / REG_VCOUNT.
 * Link: https://gbadev.net/gbadoc/registers.html#REG_VCOUNT */
typedef struct {
  readonly line : 16;
} __attribute__((packed)) reg_vcount_t;

_STATIC_ASSERT_SIZE_BITS(reg_vcount_t, 16);

/* 0x04000008 - Background Registers.
 * Link: https://gbadev.net/gbadoc/registers.html#background-registers */

/* 0x04000008 - BG0CNT.
 * 0x0400000A - BG1CNT.
 * 0x0400000C - BG2CNT.
 * 0x0400000E - BG3CNT.
 * Link: https://gbadev.net/gbadoc/registers.html#REG_BGCNT */
typedef struct {
  priority_t priority       : 2;
  tiledata_start_t td_start : 2;
  padding(2);
  reg mosiac                : 1;
  color_pallete_t pallete   : 1;
  reg td_map_start          : 5;
  reg screen_over           : 1;
  tilemap_size_t tm_sz      : 2;
} __attribute__((packed)) reg_bgcnt_t;

_STATIC_ASSERT_SIZE_BITS(reg_bgcnt_t, 16);

/* 0x04000010 - 0x0400001E - Horizontal/Vertical Scroll Co-ordinates.
 * Link: https://gbadev.net/gbadoc/registers.html#REG_BGOFS */
typedef struct {
  swriteonly offset : 10;
  padding(6);
} __attribute__((packed)) reg_bgofs_t;

_STATIC_ASSERT_SIZE_BITS(reg_bgofs_t, 16);

/* 0x04000020 - 0x04000026 BG2 Source/Destination X/Y Pixel Increment (Write Only).
 * 0x04000030 - 0x04000036 BG3 Source/Destination X/Y Pixel Increment (Write Only).
 * Link: https://gbadev.net/gbadoc/registers.html#background-rotation-scaling-registers */
typedef struct {
  writeonly fraction : 8;
  writeonly integer  : 7;
  writeonly sign     : 1;
} __attribute__((packed)) reg_bgp_t;

_STATIC_ASSERT_SIZE_BITS(reg_bgp_t, 16);

/* 0x04000028 - X Coordinate for BG2 Rotational Background (Write Only).
 * 0x0400002C - Y Coordinate for BG2 Rotational Background (Write Only).
 * 0x04000038 - X Coordinate for BG3 Rotational Background (Write Only).
 * 0x0400003C - Y Coordinate for BG3 Rotational Background (Write Only).
 * Link: https://gbadev.net/gbadoc/registers.html#REG_BGX */
typedef struct {
  writeonly32 fraction : 8;
  writeonly32 integer  : 19;
  writeonly32 sign     : 1;
  padding(4);
} __attribute__((packed)) reg_bgxy_t;

_STATIC_ASSERT_SIZE_BITS(reg_bgxy_t, 32);

/* 0x04000040 - 0x0400004A - Windowing Registers.
 * Link: https://gbadev.net/gbadoc/registers.html#windowing-registers */

/* 0x04000040 - REG_WIN0H Window 0 X Coordinates) (Write Only).
 * 0x04000042 - REG_WIN1H Window 1 X Coordinates) (Write Only).
 * Link: https://gbadev.net/gbadoc/registers.html#windowing-registers */
typedef struct {
  struct  { writeonly x : 8; } __attribute__((packed)) right;
  struct  { writeonly x : 8; } __attribute__((packed)) left;
} __attribute__((packed)) reg_winh_t;

_STATIC_ASSERT_SIZE_BITS(reg_winh_t, 16);

/* 0x04000044 - REG_WIN0V Window 0 Y Coordinates) (Write Only).
 * 0x04000046 - REG_WIN1V Window 1 Y Coordinates) (Write Only).
 * Link: https://gbadev.net/gbadoc/registers.html#windowing-registers */
typedef struct {
  struct  { writeonly y : 8; } __attribute__((packed)) bottom;
  struct  { writeonly y : 8; } __attribute__((packed)) top;
} __attribute__((packed)) reg_winv_t;

_STATIC_ASSERT_SIZE_BITS(reg_winv_t, 16);

/* 0x04000048 - REG_WININ (Inside Window Settings).
 * Link: https://gbadev.net/gbadoc/registers.html#REG_WININ */
typedef struct {
  struct {
    reg bg0     : 1;
    reg bg1     : 1;
    reg bg2     : 1;
    reg bg3     : 1;
    reg sprites : 1;
    reg blends  : 1;
    padding(2);
  } __attribute__((packed)) win0;
  struct {
    reg bg0     : 1;
    reg bg1     : 1;
    reg bg2     : 1;
    reg bg3     : 1;
    reg sprites : 1;
    reg blends  : 1;
    padding(2);
  } __attribute__((packed)) win1;
} __attribute__((packed)) reg_winin_t;

_STATIC_ASSERT_SIZE_BITS(reg_winin_t, 16);

/* 0x0400004A - REG_WINOUT (Outside Window and Sprite Window).
 * Link: https://gbadev.net/gbadoc/registers.html#REG_WINOUT */
typedef struct {
  reg bg0_out            : 1;
  reg bg1_out            : 1;
  reg bg2_out            : 1;
  reg bg3_out            : 1;
  reg sprites_win0       : 1;
  reg blends_win0        : 1;
  padding(2);
  reg bg0_sprite_win     : 1;
  reg bg1_sprite_win     : 1;
  reg bg2_sprite_win     : 1;
  reg bg3_sprite_win     : 1;
  reg sprites_sprite_win : 1;
  reg blends_sprite_win  : 1;
  padding(2);
} __attribute__((packed)) reg_winout_t;

_STATIC_ASSERT_SIZE_BITS(reg_winout_t, 16);

/* 0x0400004C - REG_MOSAIC (Write Only).
 * Link: https://gbadev.net/gbadoc/registers.html#REG_MOSAIC */
typedef struct {
  struct {
    writeonly size_x : 4;
    writeonly size_y : 4;
  } __attribute__((packed)) bg;
  struct {
    writeonly size_x : 4;
    writeonly size_y : 4;
  } __attribute__((packed)) sprite;
} __attribute__((packed)) reg_mosaic_t;

_STATIC_ASSERT_SIZE_BITS(reg_mosaic_t, 16);

/* 0x04000050 - REG_BLDCNT.
 * Link: https://gbadev.net/gbadoc/registers.html#REG_BLDCNT */
typedef struct {
  struct {
    reg bg0           : 1;
    reg bg1           : 1;
    reg bg2           : 1;
    reg bg3           : 1;
    reg sprites       : 1;
    reg backdrop      : 1;
    blend_mode_t mode : 2;    
  } __attribute__((packed)) source;
  struct {
    reg bg0           : 1;
    reg bg1           : 1;
    reg bg2           : 1;
    reg bg3           : 1;
    reg sprites       : 1;
    reg backdrop      : 1;
    padding(2);
  } __attribute__((packed)) target;
} __attribute__((packed)) reg_bldcnt_t;

_STATIC_ASSERT_SIZE_BITS(reg_bldcnt_t, 16);

/* 0x04000052 - REG_BLDALPHA (Write Only). 
 * Link: https://gbadev.net/gbadoc/registers.html#REG_BLDALPHA */
typedef struct {
  struct {
    writeonly coff : 5;
    padding(3);
  } __attribute__((packed)) a;
  struct {
    writeonly coff : 5;
    padding(3);
  } __attribute__((packed)) b;
} __attribute__((packed)) reg_bldalpha_t;

_STATIC_ASSERT_SIZE_BITS(reg_bldalpha_t, 16);

/* 0x04000054 - REG_BLDY (Write Only).
 * Link: https://gbadev.net/gbadoc/registers.html#REG_BLDY */
typedef struct {
  writeonly fade : 5;
  padding(11);
} __attribute__((packed)) reg_bldy_t;

_STATIC_ASSERT_SIZE_BITS(reg_bldy_t, 16);

typedef struct {
  /* 0x04000000 */ reg_dispcnt_t  dispcnt;
  /* 0x04000002 */ padding_bytes(2);
  /* 0x04000004 */ reg_dispstat_t dispstat;
  /* 0x04000006 */ reg_vcount_t   vcount;
  /* 0x04000008 */ reg_bgcnt_t    bg0cnt;
  /* 0x0400000A */ reg_bgcnt_t    bg1cnt;
  /* 0x0400000C */ reg_bgcnt_t    bg2cnt;
  /* 0x0400000E */ reg_bgcnt_t    bg3cnt;
  /* 0x04000010 */ reg_bgofs_t    bg0hofs;
  /* 0x04000012 */ reg_bgofs_t    bg0vofs;
  /* 0x04000014 */ reg_bgofs_t    bg1hofs;
  /* 0x04000016 */ reg_bgofs_t    bg1vofs;
  /* 0x04000018 */ reg_bgofs_t    bg2hofs;
  /* 0x0400001A */ reg_bgofs_t    bg2vofs;
  /* 0x0400001C */ reg_bgofs_t    bg3hofs;
  /* 0x0400001E */ reg_bgofs_t    bg3vofs;
  /* 0x04000020 */ reg_bgp_t      bg2pa;
  /* 0x04000022 */ reg_bgp_t      bg2pb;
  /* 0x04000024 */ reg_bgp_t      bg2pc;
  /* 0x04000026 */ reg_bgp_t      bg2pd;
  /* 0x04000028 */ reg_bgxy_t     bg2x;
  /* 0x0400002C */ reg_bgxy_t     bg2y;
  /* 0x04000030 */ reg_bgp_t      bg3pa;
  /* 0x04000032 */ reg_bgp_t      bg3pb;
  /* 0x04000034 */ reg_bgp_t      bg3pc;
  /* 0x04000036 */ reg_bgp_t      bg3pd;
  /* 0x04000038 */ reg_bgxy_t     bg3x;
  /* 0x0400003C */ reg_bgxy_t     bg3y;
  /* 0x04000040 */ reg_winh_t     win0h;
  /* 0x04000042 */ reg_winh_t     win1h;
  /* 0x04000044 */ reg_winv_t     win0v;
  /* 0x04000046 */ reg_winv_t     win1v;
  /* 0x04000048 */ reg_winin_t    winin;
  /* 0x0400004A */ reg_winout_t   winout;
  /* 0x0400004C */ reg_mosaic_t   mosaic;
  /* 0x0400004E */ padding_bytes(2);
  /* 0x04000050 */ reg_bldcnt_t   bldcnt;
  /* 0x04000052 */ reg_bldalpha_t bldalpha;
  /* 0x04000054 */ reg_bldy_t     bldy;
} __attribute__((packed)) mmio_display_t;

_STATIC_ASSERT_SIZE_BYTES(mmio_display_t, 0x56);

extern volatile mmio_display_t GBA_MMIO_DISPLAY;

#endif // MMIO_DISPLAY_H