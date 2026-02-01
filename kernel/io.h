#pragma once

/**
 * io.h - Port I/O operations
 * 
 * Provides inline assembly functions for reading from and writing to
 * I/O ports, used for hardware communication.
 */

/**
 * Read a byte from an I/O port.
 * 
 * @param port The I/O port address
 * @return The byte value read from the port
 */
static inline unsigned char inb(unsigned short port) {
    unsigned char result;
    __asm__ volatile ("inb %1, %0" : "=a"(result) : "Nd"(port));
    return result;
}

/**
 * Write a byte to an I/O port.
 * 
 * @param port The I/O port address
 * @param data The byte value to write
 */
static inline void outb(unsigned short port, unsigned char data) {
    __asm__ volatile ("outb %0, %1" : : "a"(data), "Nd"(port));
}
