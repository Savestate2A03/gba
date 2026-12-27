/* linker-resolved symbols to important GBA memory registers */

INCLUDE cart.ld

GBA_MMIO_DISPLAY = 0x04000000;
GBA_MMIO_SOUND   = 0x04000060;
GBA_MMIO_DMA     = 0x040000B0;
GBA_MMIO_TIMER   = 0x04000100;
GBA_MMIO_SERIAL  = 0x04000120;
GBA_MMIO_KEYPAD  = 0x04000130;
GBA_MMIO_JOYBUS  = 0x04000140;
GBA_MMIO_IR      = 0x04000200;
GBA_MMIO_SYSTEM  = 0x04000300;

/* This is not documented enough to include this (yet) */
/* GBA_MMIO_SERIAL_PORT_MODE_AND_CNT = 0x04000134;     */