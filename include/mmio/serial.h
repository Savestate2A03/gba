#ifndef MMIO_SERIAL_H
#define MMIO_SERIAL_H

/* Reference: https://gbadev.net/gbadoc/registers.html#serial-communication-registers */

#include "types.h"
#include "static_assert.h"
#include "macros.h"

// 0x04000120 - 0x0400012A (Serial Communication Registers)

typedef enum : reg {
  BAUD_RATE_9600   = 0b00,
  BAUD_RATE_38400  = 0b01,
  BAUD_RATE_57600  = 0b10,
  BAUD_RATE_115200 = 0b11,
} baud_rate_t;

typedef enum : reg {
  SERIAL_ID_MASTER = 0b00,
  SERIAL_ID_SLAVE1 = 0b01,
  SERIAL_ID_SLAVE2 = 0b10,
  SERIAL_ID_SLAVE3 = 0b11,
} serial_id_t;

typedef enum : reg {
  COMM_MODE_8_BIT     = 0b00,
  COMM_MODE_32_BIT    = 0b01,
  COMM_MODE_MULTILINK = 0b10,
  COMM_MODE_UART      = 0b11,
} comm_mode_t;

/* 0x04000128 - REG_SCCNT_L (Serial Communication channel control register).
 * Link: https://gbadev.net/gbadoc/registers.html#REG_SCCNT_L */
typedef struct {
  baud_rate_t baud_rate : 2;
  reg si                : 1;
  reg sd                : 1;
  serial_id_t id        : 2;
  readonly error        : 1;
  reg start_tx          : 1;
  padding(4);
  comm_mode_t comm_mode : 2;
  reg comm_ir           : 1;
  padding(1);
} __attribute__((packed)) reg_sccnt_t;

_STATIC_ASSERT_SIZE_BITS(reg_sccnt_t, 16);

typedef struct {
  union {
    // SPI Mode ///////////////////////////////////////////////////
    struct {
      /* 0x04000120 */ padding_bytes(2); // unused in normal/spi mode
      /* 0x04000122 */ padding_bytes(2); // unused in normal/spi mode
      /* 0x04000124 */ padding_bytes(2); // unused in normal/spi mode
      /* 0x04000126 */ padding_bytes(2); // unused in normal/spi mode
      /* 0x04000128 */ reg_sccnt_t sccnt;
      union /* 8-bit width for normal/spi mode */ {
      /* 0x0400012A */ u8 tx : 8; // shares memory with rx
      /* 0x0400012A */ u8 rx : 8; // shares memory with tx
      };
      /* 0x0400012B */ padding(8);
    } __attribute__((packed)) spi;

    // Multiplay Mode /////////////////////////////////////////////
    struct {
      /* 0x04000120 */ readonly    scd0; // data from master/slave0
      /* 0x04000122 */ readonly    scd1; // data from slave1
      /* 0x04000124 */ readonly    scd2; // data from slave2
      /* 0x04000126 */ readonly    scd3; // data from slave3
      /* 0x04000128 */ reg_sccnt_t sccnt;
      /* 0x0400012A */ u16         tx;   // 16-bit width for multiplay mode
    } __attribute__((packed)) multiplay;

    // UART Mode //////////////////////////////////////////////////
    struct {
      /* 0x04000120 */ padding_bytes(2); // unused in uart mode
      /* 0x04000122 */ padding_bytes(2); // unused in uart mode
      /* 0x04000124 */ padding_bytes(2); // unused in uart mode
      /* 0x04000126 */ padding_bytes(2); // unused in uart mode
      /* 0x04000128 */ reg_sccnt_t sccnt;
      union /* 8-bit width for uart mode */ {
      /* 0x0400012A */ u8 tx_fifo : 8; // shares memory with rx_fifo
      /* 0x0400012A */ u8 rx_fifo : 8; // shares memory with tx_fifo
      };
      /* 0x0400012B */ padding(8);
    } __attribute__((packed)) uart;
  };
} __attribute__((packed)) mmio_serial_t;

_STATIC_ASSERT_SIZE_BYTES(mmio_serial_t, 0xC);

extern volatile mmio_serial_t GBA_MMIO_SERIAL;

#endif // MMIO_SERIAL_H