#ifndef GBA_H
#define GBA_H

/* Reference: https://gbadev.net/gbadoc/registers.html */

#include "types.h"
#include "static_assert.h"

// 0x04000000 - 0x04000054 - Graphics Hardware Registers 

typedef enum : u16 {
  MODE_0 = 0b000,
  MODE_1 = 0b001,
  MODE_2 = 0b010,
  MODE_3 = 0b011,
  MODE_4 = 0b100,
  MODE_5 = 0b101,
} video_mode_t;

typedef enum : u16 {
  HIGHEST = 0b00,
  HIGH    = 0b01,
  LOW     = 0b10,
  LOWEST  = 0b11,
} priority_t;

typedef enum : u16 {
  TILEDATA_0x0000 = 0b00,
  TILEDATA_0x4000 = 0b01,
  TILEDATA_0x8000 = 0b10,
  TILEDATA_0xC000 = 0b11,
} tiledata_start_t;

typedef enum : u16 {
  COLOR_PALLETE_256 = 0b0,
  COLOR_PALLETE_16  = 0b1,
} color_pallete_t;

typedef enum : u16 {
  TEXT_TILEMAP_32x32         = 0b00,
  ROTATIONAL_TILEMAP_16x16   = 0b00,
  TEXT_TILEMAP_64x32         = 0b01,
  ROTATIONAL_TILEMAP_32x32   = 0b01,
  TEXT_TILEMAP_32x64         = 0b10,
  ROTATIONAL_TILEMAP_64x64   = 0b10,
  TEXT_TILEMAP_64x64         = 0b11,
  ROTATIONAL_TILEMAP_128x128 = 0b11,
} tilemap_size_t;

typedef enum : u16 {
  BLEND_ALL_EFFECTS_OFF       = 0b00,
  BLEND_ALPHA_BLEND           = 0b01,
  BLEND_LIGHTEN_FADE_TO_WHITE = 0b10,
  BLEND_DARKEN_FADE_TO_BLACK  = 0b11,
} blend_mode_t;

typedef struct {
  video_mode_t mode   : 3;
  ro_u16 gbc          : 1;
  u16 bitmap_start    : 1;
  u16 hblank_proc     : 1;
  u16 sprite_vram_dim : 1;
  u16 disp_blank      : 1;
  u16 bg0             : 1;
  u16 bg1             : 1;
  u16 bg2             : 1;
  u16 bg3             : 1;
  u16 sprites         : 1;
  u16 win_0           : 1;
  u16 win_1           : 1;
  u16 sprite_win      : 1;
} __attribute__((packed)) reg_dispcnt_t;

_STATIC_ASSERT_SIZE_BITS(reg_dispcnt_t, 16);

typedef struct {
  ro_u16 vrefresh : 1;
  ro_u16 hrefresh : 1;
  ro_u16 vcount   : 1;
  u16 vblank_irq  : 1;
  u16 hblank_irq  : 1;
  u16 vcount_irq  : 1;
  u16 _unused     : 2;
  u16 vcount_line : 8;
} __attribute__((packed)) reg_dispstat_t;

_STATIC_ASSERT_SIZE_BITS(reg_dispstat_t, 16);

typedef struct {
  priority_t priority             : 2;
  tiledata_start_t tiledata_start : 2;
  u16 _unused                     : 2;
  u16 mosiac                      : 1;
  color_pallete_t color_pallete   : 1;
  u16 tiledata_map_start          : 5;
  u16 screen_over                 : 1;
  tilemap_size_t tilemap_size     : 2;
} __attribute__((packed)) reg_bgcnt_t;

_STATIC_ASSERT_SIZE_BITS(reg_bgcnt_t, 16);

typedef struct {
  wo_s16 offset : 10;
  u16 _unused   : 6;
} __attribute__((packed)) reg_bg_scroll_t;

_STATIC_ASSERT_SIZE_BITS(reg_bg_scroll_t, 16);

typedef struct {
  wo_u16 fraction : 8;
  wo_u16 integer  : 7;
  wo_u16 sign     : 1;
} __attribute__((packed)) reg_bg_rot_scl_16_t;

_STATIC_ASSERT_SIZE_BITS(reg_bg_rot_scl_16_t, 16);

typedef struct {
  wo_u32 fraction : 8;
  wo_u32 integer  : 19;
  wo_u32 sign     : 1;
  u32 _unused     : 4;
} __attribute__((packed)) reg_bg_rot_scl_32_t;

_STATIC_ASSERT_SIZE_BITS(reg_bg_rot_scl_32_t, 32);

typedef struct {
  wo_u16 x_right : 8;
  wo_u16 x_left  : 8;
} __attribute__((packed)) reg_win_coords_h_t;

_STATIC_ASSERT_SIZE_BITS(reg_win_coords_h_t, 16);

typedef struct {
  wo_u16 y_bottom : 8;
  wo_u16 y_top    : 8;
} __attribute__((packed)) reg_win_coords_v_t;

_STATIC_ASSERT_SIZE_BITS(reg_win_coords_v_t, 16);

typedef struct {
  u16 bg0_win0     : 1;
  u16 bg1_win0     : 1;
  u16 bg2_win0     : 1;
  u16 bg3_win0     : 1;
  u16 sprites_win0 : 1;
  u16 blends_win0  : 1;
  u16 _unused_0    : 2;
  u16 bg0_win1     : 1;
  u16 bg1_win1     : 1;
  u16 bg2_win1     : 1;
  u16 bg3_win1     : 1;
  u16 sprites_win1 : 1;
  u16 blends_win1  : 1;
  u16 _unused_1    : 2;
} __attribute__((packed)) reg_winin_t;

_STATIC_ASSERT_SIZE_BITS(reg_winin_t, 16);

typedef struct {
  u16 bg0_outside        : 1;
  u16 bg1_outside        : 1;
  u16 bg2_outside        : 1;
  u16 bg3_outside        : 1;
  u16 sprites_win0       : 1;
  u16 blends_win0        : 1;
  u16 _unused_0          : 2;
  u16 bg0_sprite_win     : 1;
  u16 bg1_sprite_win     : 1;
  u16 bg2_sprite_win     : 1;
  u16 bg3_sprite_win     : 1;
  u16 sprites_sprite_win : 1;
  u16 blends_sprite_win  : 1;
  u16 _unused_1          : 2;
} __attribute__((packed)) reg_winout_t;

_STATIC_ASSERT_SIZE_BITS(reg_winout_t, 16);

typedef struct {
  wo_u16 bg_size_x     : 4;
  wo_u16 bg_size_y     : 4;
  wo_u16 sprite_size_x : 4;
  wo_u16 sprite_size_y : 4;
} __attribute__((packed)) reg_mosaic_t;

_STATIC_ASSERT_SIZE_BITS(reg_mosaic_t, 16);

typedef struct {
  u16 src_bg0         : 1;
  u16 src_bg1         : 1;
  u16 src_bg2         : 1;
  u16 src_bg3         : 1;
  u16 src_sprites     : 1;
  u16 src_backdrop    : 1;
  blend_mode_t mode   : 2;
  u16 target_bg0      : 1;
  u16 target_bg1      : 1;
  u16 target_bg2      : 1;
  u16 target_bg3      : 1;
  u16 target_sprites  : 1;
  u16 target_backdrop : 1;
  u16 _unused         : 2;
} __attribute__((packed)) reg_bldcnt_t;

_STATIC_ASSERT_SIZE_BITS(reg_bldcnt_t, 16);

typedef struct {
  wo_u16 coeff_a : 5;
  u16 _unused_0  : 3;
  wo_u16 coeff_b : 5;
  u16 _unused_1  : 3;
} __attribute__((packed)) reg_bldalpha_t;

_STATIC_ASSERT_SIZE_BITS(reg_bldalpha_t, 16);

typedef struct {
  wo_u16 fade_value : 5;
  u16 _unused       : 11;
} __attribute__((packed)) reg_bldy_t;

_STATIC_ASSERT_SIZE_BITS(reg_bldy_t, 16);

typedef struct {
  /* 0x04000000 */ reg_dispcnt_t       dispcnt;
  /* 0x04000002 */ u16                 _unused_0;
  /* 0x04000004 */ reg_dispstat_t      dispstat;
  /* 0x04000006 */ ro_u16              vcount;
  /* 0x04000008 */ reg_bgcnt_t         bg0cnt;
  /* 0x0400000A */ reg_bgcnt_t         bg1cnt;
  /* 0x0400000C */ reg_bgcnt_t         bg2cnt;
  /* 0x0400000E */ reg_bgcnt_t         bg3cnt;
  /* 0x04000010 */ reg_bg_scroll_t     bg0hofs;
  /* 0x04000012 */ reg_bg_scroll_t     bg0vofs;
  /* 0x04000014 */ reg_bg_scroll_t     bg1hofs;
  /* 0x04000016 */ reg_bg_scroll_t     bg1vofs;
  /* 0x04000018 */ reg_bg_scroll_t     bg2hofs;
  /* 0x0400001A */ reg_bg_scroll_t     bg2vofs;
  /* 0x0400001C */ reg_bg_scroll_t     bg3hofs;
  /* 0x0400001E */ reg_bg_scroll_t     bg3vofs;
  /* 0x04000020 */ reg_bg_rot_scl_16_t bg2pa;
  /* 0x04000022 */ reg_bg_rot_scl_16_t bg2pb;
  /* 0x04000024 */ reg_bg_rot_scl_16_t bg2pc;
  /* 0x04000026 */ reg_bg_rot_scl_16_t bg2pd;
  /* 0x04000028 */ reg_bg_rot_scl_32_t bg2x;
  /* 0x0400002C */ reg_bg_rot_scl_32_t bg2y;
  /* 0x04000030 */ reg_bg_rot_scl_16_t bg3pa;
  /* 0x04000032 */ reg_bg_rot_scl_16_t bg3pb;
  /* 0x04000034 */ reg_bg_rot_scl_16_t bg3pc;
  /* 0x04000036 */ reg_bg_rot_scl_16_t bg3pd;
  /* 0x04000038 */ reg_bg_rot_scl_32_t bg3x;
  /* 0x0400003C */ reg_bg_rot_scl_32_t bg3y;
  /* 0x04000040 */ reg_win_coords_h_t  win0h;
  /* 0x04000042 */ reg_win_coords_h_t  win1h;
  /* 0x04000044 */ reg_win_coords_v_t  win0v;
  /* 0x04000046 */ reg_win_coords_v_t  win1v;
  /* 0x04000048 */ reg_winin_t         winin;
  /* 0x0400004A */ reg_winout_t        winout;
  /* 0x0400004C */ reg_mosaic_t        mosaic;
  /* 0x0400004E */ u16                 _unused_1;
  /* 0x04000050 */ reg_bldcnt_t        bldcnt;
  /* 0x04000052 */ reg_bldalpha_t      bldalpha;
  /* 0x04000054 */ reg_bldy_t          bldy;
} __attribute__((packed)) mmio_gfx_t;

_STATIC_ASSERT_SIZE_BYTES(mmio_gfx_t, 0x56);

extern volatile mmio_gfx_t GBA_MMIO_DISPLAY;

#endif // GBA_H