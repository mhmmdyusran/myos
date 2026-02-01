/**
 * timer.c - Programmable Interval Timer (PIT) initialization
 * 
 * Sets up the 8254 Programmable Interval Timer for generating
 * periodic timer interrupts at 100 Hz.
 */

#include <stdint.h>
#include "io.h"

/** Volatile timer tick counter (incremented by ISR) */
volatile uint32_t timer_ticks = 0;

/** Volatile seconds counter (updated every 100 ticks) */
volatile uint32_t seconds = 0;

/**
 * Timer interrupt handler.
 * Called by the timer ISR to increment tick counter and second counter.
 */
void timer_tick(void) {
    timer_ticks++;

    /* Increment seconds counter every 100 ticks (at 100 Hz) */
    if (timer_ticks % 100 == 0) {
        seconds++;
    }
}

/**
 * Initialize the Programmable Interval Timer (PIT).
 * Configures the PIT to generate interrupts at 100 Hz.
 * 
 * Formula: frequency = 1193180 / divisor
 * For 100 Hz: divisor = 1193180 / 100 = 11931 (0x2E5B)
 */
void timer_init(void) {
    /* Calculate divisor for 100 Hz frequency */
    uint32_t divisor = 1193180 / 100;

    /* Set PIT to mode 3 (square wave), binary counting */
    outb(0x43, 0x36);
    /* Set low byte of divisor */
    outb(0x40, divisor & 0xFF);
    /* Set high byte of divisor */
    outb(0x40, (divisor >> 8) & 0xFF);
}
