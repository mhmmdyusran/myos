/**
 * kernel.c - Main kernel entry point
 * 
 * Initializes all kernel subsystems and starts the main command shell.
 * Handles the main event loop for keyboard input processing.
 */

#include "screen.h"
#include "shell/shell.h"
#include "keyboard.h"

/** Forward declarations of initialization functions */
extern void idt_init(void);
extern void pic_remap(void);
extern void timer_init(void);

/**
 * Main kernel initialization and event loop.
 * 
 * Initializes:
 * 1. Screen and display
 * 2. Interrupt descriptor table (IDT)
 * 3. Programmable Interrupt Controller (PIC)
 * 4. Timer
 * 
 * Then enters the main event loop to process keyboard input
 * and pass it to the shell.
 */
void kernel_main(void) {
    /* Disable interrupts during initialization */
    __asm__ volatile ("cli");

    /* Initialize display subsystem */
    screen_clear();
    screen_enable_cursor();
    screen_banner();

    /* Initialize CPU interrupt and timer systems */
    idt_init();
    pic_remap();
    timer_init();

    /* Enable interrupts */
    __asm__ volatile ("sti");

    /* Start the shell prompt */
    shell_start();

    /* Main event loop */
    while (1) {
        /* Poll keyboard for input */
        int ch = keyboard_getchar();
        if (ch != -1) {
            /* Process input character in shell */
            shell_handle_input(ch);
        }
        /* Halt until next interrupt */
        __asm__ volatile ("hlt");
    }
}
