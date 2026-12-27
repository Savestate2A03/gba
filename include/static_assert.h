#ifndef STATIC_ASSERT_H
#define STATIC_ASSERT_H

#include <assert.h>

#include "types.h"

#define _BITS(x)  u8[(x) >> 3]
#define _BYTES(x) u8[(x)]

#define _STATIC_ASSERT_BITS_DIVISIBLE_BY_8(bits)        \
  static_assert(                                        \
    ((bits) & 0b111) == 0,                              \
    "Expected bit count " #bits " to be divisible by 8" \
  )

#define _STATIC_ASSERT_SIZE_BITS(x, bits)               \
  _STATIC_ASSERT_BITS_DIVISIBLE_BY_8(bits);             \
  static_assert(                                        \
    sizeof(x) == sizeof(_BITS(bits)),                   \
    "Expected " #x " to be " #bits " bits"              \
  )

#define _STATIC_ASSERT_SIZE_BYTES(x, bytes)             \
  static_assert(                                        \
    sizeof(x) == sizeof(_BYTES(bytes)),                 \
    "Expected " #x " to be " #bytes " bytes"            \
  )

#endif // STATIC_ASSERT_H