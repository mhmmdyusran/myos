/**
 * pic.c - Programmable Interrupt Controller (PIC) initialization
 * 
 * Remaps the 8259 PIC interrupt vectors to avoid conflicts with
 * CPU exceptions, and enables specific interrupt lines.
 */

#include "io.h"

/**
 * Remap the 8259 Programmable Interrupt Controller.
 * 
 * Maps:
 * - Master PIC interrupts to vectors 0x20-0x27
 * - Slave PIC interrupts to vectors 0x28-0x2F
 * 
 * Also enables all interrupt lines on both PIC chips.
 */
void pic_remap(void) {
    /* Initialize master and slave PICs */
    outb(0x20, 0x11);
    outb(0xA0, 0x11);

    /* Set master PIC offset to 0x20 */
    outb(0x21, 0x20);
    /* Set slave PIC offset to 0x28 */
    outb(0xA1, 0x28);

    /* Configure cascading */
    outb(0x21, 0x04);
    outb(0xA1, 0x02);

    /* Finish initialization */
    outb(0x21, 0x01);
    outb(0xA1, 0x01);

    /* Enable all interrupts */
    outb(0x21, 0x0);
    outb(0xA1, 0x0);
}
