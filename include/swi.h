#ifndef SWI_H
#define SWI_H

/* Implementations can be found in src/asm/swi.s  */
/* Reference: https://gbadev.net/gbadoc/bios.html */

#include "types.h"
#include "macros.h"
#include "mmio/dma.h"

// -------------------------------------------------------------
// Bios (Software Interrupts)
// Reference: https://gbadev.net/gbadoc/bios.html
// Header to call interrupts is provided in: include/swi.h
// -------------------------------------------------------------

// -- 0x00 -----------------------------------------------------

/* Resets the GBA and runs the code at address 0x02000000 or
 * 0x08000000 depending on the contents of 0x03007ffa (0 means
 * 0x08000000 and anything else means 0x02000000). */
void SWI_SoftReset(void);

// -- 0x01 -----------------------------------------------------

#define RESET_EWRAM      0b00000001
#define RESET_IWRAM      0b00000010
#define RESET_PALETTE    0b00000100
#define RESET_VRAM       0b00001000
#define RESET_OAM        0b00010000
#define RESET_SIO_REGS   0b00100000
#define RESET_SOUND_REGS 0b01000000
#define RESET_REGS       0b10000000
#define RESET_ALL        0b11111111
/* Performs a selective reset of memory and I/O registers. */
void SWI_RegisterRamReset(u32 flags);

// -- 0x02 -----------------------------------------------------

/* Halts CPU execution until an interrupt occurs. */
void SWI_Halt(void);

// -- 0x03 -----------------------------------------------------

/*   Stops the CPU and LCD until the enabled interrupt (keypad,
 *   cartridge or serial) occurs. */
void SWI_Stop(void);

// -- 0x04 -----------------------------------------------------

#define IR_VBLANK 0b0000000000000001
#define IR_HBLANK 0b0000000000000010
#define IR_VCOUNT 0b0000000000000100
#define IR_TIMER0 0b0000000000001000
#define IR_TIMER1 0b0000000000010000
#define IR_TIMER2 0b0000000000100000
#define IR_TIMER3 0b0000000001000000
#define IR_SERIAL 0b0000000010000000
#define IR_DMA0   0b0000000100000000
#define IR_DMA1   0b0000001000000000
#define IR_DMA2   0b0000010000000000
#define IR_DMA3   0b0000100000000000
#define IR_KEYPAD 0b0001000000000000
#define IR_CART   0b0010000000000000
/* Waits for the given interrupt to happen.                   */
void SWI_IntrWait(bool clear_flag, u32 flags);

// -- 0x05 -----------------------------------------------------

/* Waits for vblank to occur. Waits based on interrupt rather
 * than polling in order to save battery power.
 * Equivalent of calling IntrWait with r0 = 1 and r1 = 1. */
void SWI_VBlankIntrWait(void);

// -- 0x06 -----------------------------------------------------

typedef struct { s32 result; s32 mod; s32 _unused; s32 abs; } swi_div_t;
swi_div_t SWI_Div(s32 numerator, s32 denominator);

// -- 0x08 -----------------------------------------------------

u32 SWI_Sqrt(u32 n);

// -- 0x09 -----------------------------------------------------

s16 SWI_ArcTan(s16 n);

// -- 0x0A -----------------------------------------------------

/* Calculates the arctangent of the given point. */
s16 SWI_ArcTan2(s16 x, s16 y);

// -- 0x0B -----------------------------------------------------

typedef struct { reg count : 16; padding(9); dma_size_t size : 1; padding(6); } swi_cpuset_t;
_STATIC_ASSERT_SIZE_BITS(swi_cpuset_t, 32);
/* Performs a memory transfer. */
void SWI_CPUSet(void *src, void *dst, swi_cpuset_t ctr);

// -- 0x0C -----------------------------------------------------

/* Also performs a memory transfer, in 32-bit blocks,
 * presumably with some optimization (and limitations?). I
 * believe the register parameters are set up the same as, or
 * at least similar to, those for CPUSet. */
void SWI_CPUFastSet(void *src, void *dst, swi_cpuset_t ctr);

// -- 0x0D -----------------------------------------------------

/* Calculates the checksum of the whole BIOS by adding every
 * 32-bit word from the BIOS. */
u32 SWI_BiosChecksum(void);

// -- 0x0F -----------------------------------------------------

/* Calculates the affine parameters for sprites (rotation and
 * scaling). */
typedef struct {
  s16 sx, sy; u16 alpha;
} __attribute__((aligned(4), packed)) aff_src_t;
typedef struct {
  s16 pa, pb, pc, pd;
} __attribute__((aligned(4), packed)) aff_bg_dst_t;
typedef struct {
  u16 f0[3]; s16 pa;
  u16 f1[3]; s16 pb;
  u16 f2[3]; s16 pc;
  u16 f3[3]; s16 pd;
} __attribute__((aligned(4), packed)) aff_obj_dst_t;
_STATIC_ASSERT_SIZE_BITS(aff_src_t, 64);
_STATIC_ASSERT_SIZE_BITS(aff_bg_dst_t, 64);
_STATIC_ASSERT_SIZE_BYTES(aff_obj_dst_t, 32);

void SWI_BgAffineSet(aff_src_t *src, aff_bg_dst_t *dst, u32 count);
void SWI_ObjAffineSet(aff_src_t *src, aff_obj_dst_t *dst, u32 count);

/* Nonsense, ignore for now */
// #define ARG_COUNT(...) ARG_COUNT_(__VA_ARGS__,ARG_SEQ_N())
// #define ARG_COUNT_(...) ARG_N(__VA_ARGS__)
// #define ARG_N(_1, _2, _3, _4, _5, _6, _7, _8, N, ...) N
// #define ARG_SEQ_N() 8, 7, 6, 5, 4, 3, 2, 1, 0
// 
// #ifdef __thumb__
//   #define SWI_ASM(N) "swi #" #N
// #else
//   #define SWI_ASM(N) "swi #" #N " << 16"
// #endif
// 
// void _test(void) {
//   ({
//     struct asm_reg_t { u32 r0; u32 r1; u32 r2; u32 r3; } __attribute__((packed));
//     register volatile u32 r0 asm("r0");
//     register volatile u32 r1 asm("r1");
//     register volatile u32 r2 asm("r2");
//     register volatile u32 r3 asm("r3");
//     asm volatile(
//       SWI_ASM(0x00)
//       // output operand list
//       : "+r" (r0), "+r" (r1), "+r" (r2), "+r" (r3)
//       // input operand list
//       :
//       // clobber list
//       : "memory"
//     );
//     struct asm_reg_t values = {r0, r1, r2, r3};
//   });
// }

// static inline __attribute__((always_inline)) asm_reg_t _swi(u32 _r0, u32 _r1, u32 _r2, u32 _r3);

#endif // SWI_H