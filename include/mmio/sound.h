#ifndef MMIO_SOUND_H
#define MMIO_SOUND_H

/* Reference: https://gbadev.net/gbadoc/registers.html#sound-control */

#include "types.h"
#include "static_assert.h"
#include "macros.h"

// 0x04000060 - 0x040000A6 - Sound Controls 

typedef enum : reg {
  SWEEP_FREQ_INC = 0b0,
  SWEEP_FREQ_DEC = 0b1,
} sweep_freq_t;

typedef enum : reg {
  SWEEP_TIME_DISABLE = 0b000,
  SWEEP_TIME_1       = 0b001, // Ts=1 / 128khz (7.8 ms)
  SWEEP_TIME_2       = 0b010, // Ts=2 / 128khz (15.6 ms)
  SWEEP_TIME_3       = 0b011, // Ts=3 / 128 khz (23.4 ms)
  SWEEP_TIME_4       = 0b100, // Ts=4 / 128 khz (31.3 ms)
  SWEEP_TIME_5       = 0b101, // Ts=5 / 128 khz (39.1 ms)
  SWEEP_TIME_6       = 0b110, // Ts=6 / 128 khz (46.9 ms)
  SWEEP_TIME_7       = 0b111, // Ts=7 / 128 khz (54.7 ms)
} sweep_time_t;

typedef enum : reg {
  DUTY_CYCLE_12_5_PCT = 0b00,
  DUTY_CYCLE_25_0_PCT = 0b01,
  DUTY_CYCLE_50_0_PCT = 0b10,
  DUTY_CYCLE_75_0_PCT = 0b11,
} wave_duty_t;

typedef enum : reg {
  ENVELOPE_MODE_DEC = 0b0,
  ENVELOPE_MODE_INC = 0b1,
} env_mode_t;

typedef enum : reg {
  BANK_MODE_2_BY_32 = 0b0,
  BANK_MODE_1_BY_64 = 0b1,
} bank_mode_t;

typedef enum : reg {
  VOLUME_RATIO_MUTE = 0b000,
  VOLUME_RATIO_100  = 0b001,
  VOLUME_RATIO_75   = 0b100,
  VOLUME_RATIO_50   = 0b010,
  VOLUME_RATIO_25   = 0b011,
} vol_ratio_t;

typedef enum : reg {
  OUTPUT_RATIO_25  = 0b00,
  OUTPUT_RATIO_50  = 0b01,
  OUTPUT_RATIO_100 = 0b10,
  OUTPUT_RATIO_UNK = 0b11,
} output_ratio_t;

typedef enum : reg {
  DIRECT_OUTPUT_RATIO_50  = 0b0,
  DIRECT_OUTPUT_RATIO_100 = 0b1,
} direct_output_ratio_t;

typedef enum : reg {
  TIMED_SOUND_CONTINOUS = 0b0,
  TIMED_SOUND_SPECIFIED = 0b1,
} timed_snd_t;

typedef enum : reg {
  CLK_DIV_FREQ_F_MUL_2 = 0b000,
  CLK_DIV_FREQ_F       = 0b001,
  CLK_DIV_FREQ_F_DIV_2 = 0b010,
  CLK_DIV_FREQ_F_DIV_3 = 0b011,
  CLK_DIV_FREQ_F_DIV_4 = 0b100,
  CLK_DIV_FREQ_F_DIV_5 = 0b101,
  CLK_DIV_FREQ_F_DIV_6 = 0b110,
  CLK_DIV_FREQ_F_DIV_7 = 0b111,
} clk_div_freq_t;

typedef enum : reg {
  CTR_STAGES_15 = 0b0,
  CTR_STAGES_7  = 0b1,  
} ctr_stage_t;

typedef enum : reg {
  CTR_PRESTEP_FREQ_Q_DIV_2        = 0b0000,
  CTR_PRESTEP_FREQ_Q_DIV_2_POW_2  = 0b0001,
  CTR_PRESTEP_FREQ_Q_DIV_2_POW_3  = 0b0010,
  CTR_PRESTEP_FREQ_Q_DIV_2_POW_4  = 0b0011,
  CTR_PRESTEP_FREQ_Q_DIV_2_POW_5  = 0b0100,
  CTR_PRESTEP_FREQ_Q_DIV_2_POW_6  = 0b0101,
  CTR_PRESTEP_FREQ_Q_DIV_2_POW_7  = 0b0110,
  CTR_PRESTEP_FREQ_Q_DIV_2_POW_8  = 0b0111,
  CTR_PRESTEP_FREQ_Q_DIV_2_POW_9  = 0b1000,
  CTR_PRESTEP_FREQ_Q_DIV_2_POW_10 = 0b1001,
  CTR_PRESTEP_FREQ_Q_DIV_2_POW_11 = 0b1010,
  CTR_PRESTEP_FREQ_Q_DIV_2_POW_12 = 0b1011,
  CTR_PRESTEP_FREQ_Q_DIV_2_POW_13 = 0b1100,
  CTR_PRESTEP_FREQ_Q_DIV_2_POW_14 = 0b1101,
  CTR_PRESTEP_FREQ_UNUSED_1       = 0b1110,
  CTR_PRESTEP_FREQ_UNUSED_2       = 0b1111,
} ctr_prestep_freq_t;

typedef enum : readonly {
  SND_STATUS_STOPPED = 0b0,
  SND_STATUS_PLAYING = 0b1,
} snd_status_t;

typedef enum : reg {
  AMP_RES_9_BIT_32768_HZ  = 0b00,
  AMP_RES_8_BIT_65536_HZ  = 0b01,
  AMP_RES_7_BIT_131072_HZ = 0b10,
  AMP_RES_6_BIT_262144_HZ = 0b11,
} amp_res_t;

/* 0x04000060 - REG_SOUND1CNT_L (Sound 1 Sweep control).
 * Link: https://gbadev.net/gbadoc/registers.html#REG_SOUND1CNT_L */
typedef struct {
  reg shifts        : 3;
  sweep_freq_t freq : 1;
  sweep_time_t time : 3;
  padding(9);
} __attribute__((packed)) reg_sound1cnt_l_t;

_STATIC_ASSERT_SIZE_BITS(reg_sound1cnt_l_t, 16);

/* 0x04000062 - REG_SOUND1CNT_H (Sound 1 Length, wave duty and envelope control).
 * 0x04000068 - REG_SOUND2CNT_L (Sound 2 Length, wave duty and envelope control).
 * Link: https://gbadev.net/gbadoc/registers.html#REG_SOUND1CNT_H */
typedef struct {
  writeonly length : 6;
  wave_duty_t duty : 2;
  struct {
    reg step        : 3;
    env_mode_t mode : 1;
    reg init_volume : 4;
  } __attribute__((packed)) envelope;
} __attribute__((packed)) reg_sound1cnt_h_t;
// shared bitfield layouts
typedef reg_sound1cnt_h_t reg_sound2cnt_l_t;

_STATIC_ASSERT_SIZE_BITS(reg_sound1cnt_h_t, 16);
_STATIC_ASSERT_SIZE_BITS(reg_sound2cnt_l_t, 16);

/* 0x04000064 - REG_SOUND1CNT_X (Sound 1 Frequency, reset and loop control).
 * 0x0400006C - REG_SOUND2CNT_H (Sound 2 Frequency, reset and loop control).
 * 0x04000074 - REG_SOUND3CNT_X (Sound 3 Frequency, reset and loop control).
 * Link: https://gbadev.net/gbadoc/registers.html#REG_SOUND1CNT_X */
typedef struct {
  writeonly freq    : 11;
  padding(3);
  timed_snd_t timed : 1;
  writeonly reset   : 1;
} __attribute__((packed)) reg_sound1cnt_x_t;
// shared bitfield layouts
typedef reg_sound1cnt_x_t reg_sound2cnt_h_t; 
typedef reg_sound1cnt_x_t reg_sound3cnt_x_t;

_STATIC_ASSERT_SIZE_BITS(reg_sound1cnt_x_t, 16);
_STATIC_ASSERT_SIZE_BITS(reg_sound2cnt_h_t, 16);
_STATIC_ASSERT_SIZE_BITS(reg_sound3cnt_x_t, 16);

/* 0x04000070 - REG_SOUND3CNT_L (Sound 3 Enable and wave ram bank control).
 * Link: https://gbadev.net/gbadoc/registers.html#REG_SOUND3CNT_L */
typedef struct {
  padding(5);
  bank_mode_t bank_mode : 1;
  reg bank_select       : 1;
  reg enable            : 1;
  padding(8);
} __attribute__((packed)) reg_sound3cnt_l_t;

_STATIC_ASSERT_SIZE_BITS(reg_sound3cnt_l_t, 16);

/* 0x04000072 - REG_SOUND3CNT_H (Sound 3 Sound length and output level control).
 * Link: https://gbadev.net/gbadoc/registers.html#REG_SOUND3CNT_H */
typedef struct {
  writeonly length  : 8;
  padding(5);
  vol_ratio_t ratio : 3;
} __attribute__((packed)) reg_sound3cnt_h_t;

_STATIC_ASSERT_SIZE_BITS(reg_sound3cnt_h_t, 16);

/* 0x04000078 - REG_SOUND4CNT_L (Sound 4 Length, output level and envelope control).
 * Link: https://gbadev.net/gbadoc/registers.html#REG_SOUND4CNT_L */
typedef struct {
  writeonly length : 6;
  padding(2);
  struct {
    reg step        : 3;
    env_mode_t mode : 1;
    reg init_volume : 4;
  } __attribute__((packed)) envelope;
} __attribute__((packed)) reg_sound4cnt_l_t;

_STATIC_ASSERT_SIZE_BITS(reg_sound4cnt_l_t, 16);

/* 0x0400007C - REG_SOUND4CNT_H (Sound 4 Noise parameters, reset and loop control).
 * Link: https://gbadev.net/gbadoc/registers.html#REG_SOUND4CNT_H */
typedef struct {
  clk_div_freq_t clk_div_freq         : 3;
  ctr_stage_t ctr_stage               : 1;
  ctr_prestep_freq_t ctr_prestep_freq : 4;
  padding(6);
  timed_snd_t timed                   : 1;
  writeonly reset                     : 1;
} __attribute__((packed)) reg_sound4cnt_h_t;

/* 0x04000080 - REG_SOUNDCNT_L (Sound 1-4 Output level and Stereo control).
 * Link: https://gbadev.net/gbadoc/registers.html#REG_SOUNDCNT_L */
typedef struct {
  struct {
    reg left  : 3;
    reg vin_l : 1; // unknown if working
    reg right : 3;
    reg vin_r : 1; // unknown if working
  } __attribute__((packed)) volume;
  struct {
    reg snd1_left  : 1;
    reg snd2_left  : 1;
    reg snd3_left  : 1;
    reg snd4_left  : 1;
    reg snd1_right : 1;
    reg snd2_right : 1;
    reg snd3_right : 1;
    reg snd4_right : 1;
  } __attribute__((packed)) output;
} __attribute__((packed)) reg_soundcnt_l_t;

_STATIC_ASSERT_SIZE_BITS(reg_soundcnt_l_t, 16);

/* 0x04000082 - REG_SOUNDCNT_H (Direct Sound control and Sound 1-4 output ratio).
 * Link: https://gbadev.net/gbadoc/registers.html#REG_SOUNDCNT_H */
typedef struct {
  output_ratio_t ratio          : 2;
  direct_output_ratio_t a_ratio : 1;
  direct_output_ratio_t b_ratio : 1;
  padding(4);
  reg a_right            : 1;
  reg a_left             : 1;
  reg a_samprate_timer   : 1;
  writeonly a_fifo_reset : 1;
  reg b_right            : 1;
  reg b_left             : 1;
  reg b_samprate_timer   : 1;
  writeonly b_fifo_reset : 1;
} __attribute__((packed)) reg_soundcnt_h_t;

_STATIC_ASSERT_SIZE_BITS(reg_soundcnt_h_t, 16);

/* 0x04000084 - REG_SOUNDCNT_X (Master sound enable and Sound 1-4 play status). 
 * Link: https://gbadev.net/gbadoc/registers.html#REG_SOUNDCNT_X */
typedef struct {
  snd_status_t snd1_status : 1;
  snd_status_t snd2_status : 1;
  snd_status_t snd3_status : 1;
  snd_status_t snd4_status : 1;
  padding(3);
  reg master                 : 1;
  padding(8);
} __attribute__((packed)) reg_soundcnt_x_t;

_STATIC_ASSERT_SIZE_BITS(reg_soundcnt_x_t, 16);

/* 0x04000088 - REG_SOUNDBIAS (Sound bias and Amplitude resolution control).
 * Link: https://gbadev.net/gbadoc/registers.html#REG_SOUNDBIAS */
typedef struct {
  padding(1);
  // this setting should not be changed
  reg pwm_bias : 9;
  padding(4);
  // read-modify-write is required.
  // default value for bits F-E is 0b00.
  // most if not all games use 0b01 for this setting.
  amp_res_t amp_res : 2;
} __attribute__((packed)) reg_soundbias_t;

_STATIC_ASSERT_SIZE_BITS(reg_soundbias_t, 16);

/* 0x04000090 - REG_WAVE_RAM0_L (Sound 3 samples 0-3).
 * 0x04000092 - REG_WAVE_RAM0_H (Sound 3 samples 4-7).
 * 0x04000094 - REG_WAVE_RAM1_L (Sound 3 samples 8-11).
 * 0x04000096 - REG_WAVE_RAM1_H (Sound 3 samples 12-15).
 * 0x04000098 - REG_WAVE_RAM2_L (Sound 3 samples 16-19).
 * 0x0400009A - REG_WAVE_RAM2_H (Sound 3 samples 20-23).
 * 0x0400009C - REG_WAVE_RAM3_L (Sound 3 samples 23-27).
 * 0x0400009E - REG_WAVE_RAM3_H (Sound 3 samples 28-31).
 * Link: https://gbadev.net/gbadoc/registers.html#REG_WAVE_RAM */
typedef struct {
  union {
    struct {
      struct {
        reg s0 : 4;
        reg s1 : 4;
        reg s2 : 4;
        reg s3 : 4;
      } __attribute__((packed)) lo;
      struct {
        reg s0 : 4;
        reg s1 : 4;
        reg s2 : 4;
        reg s3 : 4;
      } __attribute__((packed)) hi;
    } __attribute__((packed));
    struct {
      reg s0 : 4;
      reg s1 : 4;
      reg s2 : 4;
      reg s3 : 4;
      reg s4 : 4;
      reg s5 : 4;
      reg s6 : 4;
      reg s7 : 4;
    } __attribute__((packed)) samples;
    reg32 raw : 32;
  };
} __attribute__((packed)) reg_wave_ram_t;

_STATIC_ASSERT_SIZE_BITS(reg_wave_ram_t, 32);

/* 0x040000A0 - REG_FIFO_A_L (Direct Sound channel A samples 0-1)(Write Only).
 * 0x040000A2 - REG_FIFO_A_H (Direct Sound channel A samples 2-3)(Write Only).
 * 0x040000A4 - REG_FIFO_B_L (Direct Sound channel B samples 0-1)(Write Only).
 * 0x040000A6 - REG_FIFO_B_H (Direct Sound channel B samples 2-3)(Write Only).
 * Link: https://gbadev.net/gbadoc/registers.html#REG_FIFO */

typedef struct {
  union {
    struct {
      struct {
        u8 s[2];
      } __attribute__((packed)) lo;
      struct {
        u8 s[2];
      } __attribute__((packed)) hi;
    } __attribute__((packed));
    u8 s[4];
    reg32 raw : 32;
  };
} __attribute__((packed)) reg_fifo_t;

_STATIC_ASSERT_SIZE_BITS(reg_fifo_t, 32);

typedef struct {
  /* 0x04000060 */ reg_sound1cnt_l_t sound1cnt_l;
  /* 0x04000062 */ reg_sound1cnt_h_t sound1cnt_h;
  /* 0x04000064 */ reg_sound1cnt_x_t sound1cnt_x;
  /* 0x04000066 */ padding_bytes(2);
  /* 0x04000068 */ reg_sound2cnt_l_t sound2cnt_l;
  /* 0x0400006A */ padding_bytes(2);
  /* 0x0400006C */ reg_sound2cnt_h_t sound2cnt_h;
  /* 0x0400006E */ padding_bytes(2);
  /* 0x04000070 */ reg_sound3cnt_l_t sound3cnt_l;
  /* 0x04000072 */ reg_sound3cnt_h_t sound3cnt_h;
  /* 0x04000074 */ reg_sound3cnt_x_t sound3cnt_x;
  /* 0x04000076 */ padding_bytes(2);
  /* 0x04000078 */ reg_sound4cnt_l_t sound4cnt_l;
  /* 0x0400007A */ padding_bytes(2);
  /* 0x0400007C */ reg_sound4cnt_h_t sound4cnt_h;
  /* 0x0400007E */ padding_bytes(2);
  /* 0x04000080 */ reg_soundcnt_l_t soundcnt_l;
  /* 0x04000082 */ reg_soundcnt_h_t soundcnt_h;
  /* 0x04000084 */ reg_soundcnt_x_t soundcnt_x;
  /* 0x04000086 */ padding_bytes(2);
  /* 0x04000088 */ reg_soundbias_t soundbias;
  /* 0x0400008A */ padding_bytes(6);
  /* 0x04000090 */ reg_wave_ram_t wave_ram0;
  /* 0x04000094 */ reg_wave_ram_t wave_ram1;
  /* 0x04000098 */ reg_wave_ram_t wave_ram2;
  /* 0x0400009C */ reg_wave_ram_t wave_ram3;
  /* 0x040000A0 */ reg_fifo_t fifo_a;
  /* 0x040000A4 */ reg_fifo_t fifo_b;
} __attribute__((packed)) mmio_sound_t;

_STATIC_ASSERT_SIZE_BYTES(mmio_sound_t, 0x48);

extern volatile mmio_sound_t GBA_MMIO_SOUND;

#endif // MMIO_SOUND_H