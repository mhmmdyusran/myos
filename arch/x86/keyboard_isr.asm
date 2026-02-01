; keyboard_isr.asm - PS/2 keyboard interrupt handler
;
; Handles keyboard interrupts (IRQ1).
; Reads the scancode from port 0x60 and pushes it to the keyboard buffer.

global keyboard_isr
extern keyboard_push

;
; Keyboard interrupt service routine
; Called when a key is pressed or released on the PS/2 keyboard
;
keyboard_isr:
    pusha                   ; Save all general purpose registers

    in al, 0x60             ; Read scancode from keyboard controller
    movzx eax, al           ; Zero-extend byte to 32-bit
    push eax                ; Push scancode as argument to keyboard_push
    call keyboard_push      ; Add scancode to keyboard buffer
    add esp, 4              ; Pop the argument

    mov al, 0x20            ; EOI (End Of Interrupt) command
    out 0x20, al            ; Send EOI to master PIC

    popa                    ; Restore all general purpose registers
    iretd                   ; Return from interrupt (32-bit)
