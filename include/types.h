#ifndef TYPES_H
#define TYPES_H

#include <stdint.h>
#include <stdbool.h>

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

#endif // TYPES_H