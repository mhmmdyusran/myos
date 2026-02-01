; default_isr.asm - Default interrupt service routine
;
; Provides a default ISR handler for unhandled interrupts.
; Simply saves and restores CPU state.

BITS 32
GLOBAL default_isr

;
; Default ISR handler
; Called for any unhandled interrupt vector
; Saves all general purpose registers, then restores and returns
;
default_isr:
    pusha           ; Save all general purpose registers
    popa            ; Restore all general purpose registers
    iret            ; Return from interrupt
