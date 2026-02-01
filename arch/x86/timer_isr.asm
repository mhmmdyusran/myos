; timer_isr.asm - Programmable Interval Timer interrupt handler
;
; Handles timer interrupts (IRQ0) from the 8254 PIT.
; Calls timer_tick() to increment timer counters and send EOI to PIC.

BITS 32
GLOBAL timer_isr
EXTERN timer_tick

;
; Timer interrupt service routine
; Called at regular intervals (100 Hz by default)
; Increments timer counters and notifies the PIC of interrupt completion
;
timer_isr:
    pusha               ; Save all general purpose registers
    call timer_tick     ; Call C function to handle timer tick
    mov al, 0x20        ; EOI (End Of Interrupt) command
    out 0x20, al        ; Send EOI to master PIC
    popa                ; Restore all general purpose registers
    iret                ; Return from interrupt
