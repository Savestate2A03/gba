.section    .text, "ax"
.cpu        arm7tdmi
.thumb

// -------------------------------------------------------------
// Bios (Software Interrupts)
// Reference: https://gbadev.net/gbadoc/bios.html
// Header to call interrupts is provided in: include/swi.h
// -------------------------------------------------------------

.align 2
.global SWI_SoftReset
.thumb_func
// -------------------------------------------------------------
// [0x00] SoftReset
//   Resets the GBA and runs the code at address 0x02000000 or
//   0x08000000 depending on the contents of 0x03007ffa (0 means
//   0x08000000 and anything else means 0x02000000).
// -------------------------------------------------------------
// Arguments:
//   void
// Returns:
//   void (doesn't actually return as it's a system reset)
// -------------------------------------------------------------
SWI_SoftReset:
    swi #0x00

.align 2
.global SWI_RegisterRamReset
.thumb_func
// -------------------------------------------------------------
// [0x01] RegisterRamReset
//   Performs a selective reset of memory and I/O registers.
// -------------------------------------------------------------
// Arguments:
//   r0 = reset flags
// Returns:
//   void
// -------------------------------------------------------------
SWI_RegisterRamReset:
    swi #0x01
    bx  lr

.align 2
.global SWI_Halt
.thumb_func
// -------------------------------------------------------------
// [0x02] Halt
//   Halts CPU execution until an interrupt occurs.
// -------------------------------------------------------------
// Arguments:
//   void
// Returns:
//   void
// -------------------------------------------------------------
SWI_Halt:
    swi #0x02
    bx  lr

.align 2
.global SWI_Stop
.thumb_func
// -------------------------------------------------------------
// [0x03] Stop
//   Stops the CPU and LCD until the enabled interrupt (keypad,
//   cartridge or serial) occurs.
// -------------------------------------------------------------
// Arguments:
//   void
// Returns:
//   void
// -------------------------------------------------------------
SWI_Stop:
    swi #0x03
    bx  lr

.align 2
.global SWI_IntrWait
.thumb_func
// -------------------------------------------------------------
// [0x04] IntrWait
//   Waits for the given interrupt to happen.
// -------------------------------------------------------------
// Arguments:
//   r0 = initial flag clear
//   r1 = interrupt to wait
// Returns:
//   void
// -------------------------------------------------------------
SWI_IntrWait:
    swi #0x04
    bx  lr

.align 2
.global SWI_VBlankIntrWait
.thumb_func
// -------------------------------------------------------------
// [0x05] VBlankIntrWait
//   Waits for vblank to occur. Waits based on interrupt rather
//   than polling in order to save battery power.
//
//   Equivalent of calling IntrWait with r0 = 1 and r1 = 1.
// -------------------------------------------------------------
// Arguments:
//   void
// Returns:
//   void
// -------------------------------------------------------------
SWI_VBlankIntrWait:
    swi #0x05
    bx  lr

.align 2
.global SWI_Div
.thumb_func
// -------------------------------------------------------------
// [0x06] Div
// -------------------------------------------------------------
// Arguments:
//   r0 = numerator
//   r1 = denominator
// Returns:
//   r0 = numerator/denominator
//   r1 = numerator % denominator
//   r3 = abs (numerator/denominator)
// -------------------------------------------------------------
SWI_Div:
    swi #0x06
    bx  lr

.align 2
.global SWI_DivArm
.thumb_func
// -------------------------------------------------------------
// [0x07] DivArm
// -------------------------------------------------------------
// Arguments:
//   r0 = denominator
//   r1 = numerator
// Returns:
//   r0 = numerator/denominator
//   r1 = numerator % denominator
//   r3 = abs (numerator/denominator)
// -------------------------------------------------------------
SWI_DivArm:
    swi #0x07
    bx  lr

.align 2
.global SWI_Sqrt
.thumb_func
// -------------------------------------------------------------
// [0x08] Sqrt
// -------------------------------------------------------------
// Arguments:
//   r0 = number
// Returns:
//   r0 = sqrt(number)
// -------------------------------------------------------------
SWI_Sqrt:
    swi #0x08
    bx  lr

.align 2
.global SWI_ArcTan
.thumb_func
// -------------------------------------------------------------
// [0x09] ArcTan
// -------------------------------------------------------------
// Arguments:
//   r0 = angle (signed 16-bit)
// Returns:
//   r0 = arctan(angle)
// -------------------------------------------------------------
SWI_ArcTan:
    swi #0x09
    bx  lr

.align 2
.global SWI_ArcTan2
.thumb_func
// -------------------------------------------------------------
// [0x0A] ArcTan2
//   Calculates the arctangent of the given point.
// -------------------------------------------------------------
// Arguments:
//   r0 = X (signed 16-bit)
//   r1 = Y (signed 16-bit)
// Returns:
//   r0 = arctan
// -------------------------------------------------------------
SWI_ArcTan2:
    swi #0x0A
    bx  lr

.align 2
.global SWI_CPUSet
.thumb_func
// -------------------------------------------------------------
// [0x0B] CPUSet
//   Performs a memory transfer.
// -------------------------------------------------------------
// Arguments:
//   r0 = source address
//   r1 = dest address
//   r2 = formatted like DMA transfer (guess)
//     bit 26 ...... 32 or 16 bit transfer
//     bits 15-0 ... number of transfers
// Returns:
//   void
// -------------------------------------------------------------
SWI_CPUSet:
    swi #0x0B
    bx  lr

.align 2
.global SWI_CPUFastSet
.thumb_func
// -------------------------------------------------------------
// [0x0C] CPUFastSet
//   Also performs a memory transfer, in 32-bit blocks,
//   presumably with some optimization (and limitations?). I
//   believe the register parameters are set up the same as, or
//   at least similar to, those for CPUSet.
// -------------------------------------------------------------
// Arguments:
//   r0 = source address
//   r1 = dest address
//   r2 = formatted like DMA transfer (guess)
//     bit 26 ...... 32 or 16 bit transfer
//     bits 15-0 ... number of transfers
// Returns:
//   void
// -------------------------------------------------------------
SWI_CPUFastSet:
    swi #0x0C
    bx  lr

.align 2
.global SWI_BiosChecksum
.thumb_func
// -------------------------------------------------------------
// [0x0D] BiosChecksum
//   Calculates the checksum of the whole BIOS by adding every
//   32-bit word from the BIOS.
// -------------------------------------------------------------
// Arguments:
//   void
// Returns:
//   r0 = BIOS checksum
// -------------------------------------------------------------
SWI_BiosChecksum:
    swi #0x0D
    bx  lr

// Merged into SWI_ObjAffineSet

// .align 2
// .global SWI_BgAffineSet
// .thumb_func
// // -------------------------------------------------------------
// // [0x0E] BgAffineSet
// //   Calculates the affine parameters for sprites (rotation and
// //   scaling).
// // -------------------------------------------------------------
// // Arguments:
// //   r0 = source
// //   r1 = dest
// //   r2 = number of calculations
// //   r3 = offset between calculations
// // Returns:
// //   void
// // -------------------------------------------------------------
// SWI_BgAffineSet:
//     swi #0x0E
//     bx  lr

.align 2
.global SWI_ObjAffineSet
.global SWI_BgAffineSet
.thumb_func
// -------------------------------------------------------------
// [0x0F] ObjAffineSet
//   I assume it's similar to the above.
// -------------------------------------------------------------
// Arguments:
//   r0 = source
//   r1 = dest
//   r2 = number of calculations
//   r3 = offset between calculations (2 for BG, 8 for Obj)
// Returns:
//   void
// -------------------------------------------------------------
SWI_BgAffineSet:
    push {r3}
    mov  r3, #0x02
    b    SWI_AffineSet
SWI_ObjAffineSet:
    push {r3}
    mov  r3, #0x08
    b    SWI_AffineSet
SWI_AffineSet:
    swi  #0x0F
    pop  {r3}
    bx   lr

// Unimplemented as of now:
//   0x10: BitUnPack
//   0x11: LZ77UnCompWRAM
//   0x12: LZ77UnCompVRAM
//   0x13: HuffUnComp
//   0x14: RLUnCompWRAM
//   0x15: RLUnCompVRAM
//   0x16: Diff8bitUnFilterWRAM
//   0x17: Diff8bitUnFilterVRAM
//   0x18: Diff16bitUnFilter
//   0x19: SoundBiasChange
//   0x1A: SoundDriverInit
//   0x1B: SoundDriverMode
//   0x1C: SoundDriverMain
//   0x1D: SoundDriverVSync
//   0x1E: SoundChannelClear
//   0x1F: MIDIKey2Freq
//   Ox20: MusicPlayerOpen
//   0x21: MusicPlayerStart
//   0x22: MusicPlayerStop
//   0x23: MusicPlayerContinue
//   0x24: MusicPlayerFadeOut
//   0x25: MultiBoot
//   0x26: ??
//   0x27: ??
//   0x28: SoundDriverVSyncOff
//   0x29: SoundDriverVSyncOn

.align
.end
