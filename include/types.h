#ifndef TYPES_H
#define TYPES_H

#include <stdint.h>
#include <stdbool.h>

#include "static_assert.h"

typedef uint8_t  u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

typedef int8_t   s8;
typedef int16_t  s16;
typedef int32_t  s32;
typedef int64_t  s64;

typedef float    f32;
typedef double   f64;

// read-only indicator

typedef uint8_t  ro_u8;
typedef uint16_t ro_u16;
typedef uint32_t ro_u32;
typedef uint64_t ro_u64;

typedef int8_t   ro_s8;
typedef int16_t  ro_s16;
typedef int32_t  ro_s32;
typedef int64_t  ro_s64;

// write-only indicator

typedef uint8_t  wo_u8;
typedef uint16_t wo_u16;
typedef uint32_t wo_u32;
typedef uint64_t wo_u64;

typedef int8_t   wo_s8;
typedef int16_t  wo_s16;
typedef int32_t  wo_s32;
typedef int64_t  wo_s64;

// register bit-fields

typedef u16 reg;          // unsigned
typedef u32 reg32;        // unsigned
typedef s16 sreg;         // signed
typedef s32 sreg32;       // signed
typedef u16 readonly;     // unsigned
typedef u16 writeonly;    // unsigned
typedef s16 sreadonly;    // signed
typedef s16 swriteonly;   // signed
typedef u32 readonly32;   // unsigned
typedef u32 writeonly32;  // unsigned
typedef s32 sreadonly32;  // signed
typedef s32 swriteonly32; // signed

_STATIC_ASSERT_SIZE_BITS(uint8_t, 8);
_STATIC_ASSERT_SIZE_BITS(uint16_t, 16);
_STATIC_ASSERT_SIZE_BITS(uint32_t, 32);
_STATIC_ASSERT_SIZE_BITS(uint64_t, 64);

_STATIC_ASSERT_SIZE_BITS(int8_t, 8);
_STATIC_ASSERT_SIZE_BITS(int16_t, 16);
_STATIC_ASSERT_SIZE_BITS(int32_t, 32);
_STATIC_ASSERT_SIZE_BITS(int64_t, 64);

_STATIC_ASSERT_SIZE_BITS(f32, 32);
_STATIC_ASSERT_SIZE_BITS(f64, 64);


#endif // TYPES_H