/* linker-resolved symbols to important GBA memory registers */

INCLUDE cart.ld

GBA_MMIO_DISPLAY                   = 0x04000000;
GBA_MMIO_SOUND                     = 0x04000060;
GBA_MMIO_DMA                       = 0x040000B0;
GBA_MMIO_TIMERS                    = 0x04000100;
GBA_MMIO_SERIAL_HW_CTRL_AND_DATA   = 0x04000120;
GBA_MMIO_PAD_AND_INTERRUPT_CTRL    = 0x04000130;
GBA_MMIO_SERIAL_PORT_MODE_AND_CTRL = 0x04000134;
GBA_MMIO_JOYBUS                    = 0x04000140;
GBA_MMIO_INTERRUPT_CONTROLLER      = 0x04000200;
GBA_MMIO_SYSTEM_CONTROL            = 0x04000300;

