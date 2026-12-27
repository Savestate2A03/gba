#ifndef MMIO_UNUSED_H
#define MMIO_UNUSED_H

#include "types.h" // IWYU pragma: keep

#define ____PADDING_BITS_U16_INTERNAL(BITS, COUNTER) u16 __padding_##COUNTER##__ : BITS
#define ___PADDING_BITS_U16_INTERNAL(BITS, COUNTER) ____PADDING_BITS_U16_INTERNAL(BITS, COUNTER)
#define padding(BITS) ___PADDING_BITS_U16_INTERNAL(BITS, __COUNTER__)

#define ____PADDING_BITS_U32_INTERNAL(BITS, COUNTER) u32 __padding_##COUNTER##__ : BITS
#define ___PADDING_BITS_U32_INTERNAL(BITS, COUNTER) ____PADDING_BITS_U32_INTERNAL(BITS, COUNTER)
#define padding32(BITS) ___PADDING_BITS_U32_INTERNAL(BITS, __COUNTER__)

#define ____PADDING_BYTES_INTERNAL(BYTES, COUNTER) u8 __padding_##COUNTER##__[BYTES]
#define ___PADDING_BYTES_INTERNAL(BYTES, COUNTER) ____PADDING_BYTES_INTERNAL(BYTES, COUNTER)
#define padding_bytes(BYTES) ___PADDING_BYTES_INTERNAL(BYTES, __COUNTER__)

// https://dev.to/pauljlucas/handy-cc-preprocessor-macros-27od
#define STATIC_ASSERT_EXPR(EXPR, MSG) (!!sizeof( struct { static_assert( (EXPR), MSG ); char c; } ))

#endif // MMIO_UNUSED_H
