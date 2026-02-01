/**
 * keyboard.c - PS/2 keyboard driver
 * 
 * Implements interrupt-driven keyboard input with support for extended
 * keys (arrows) and basic scancode to ASCII translation.
 */

#include <stdint.h>
#include "screen.h"

#define KB_BUF_SIZE 32  /**< Keyboard buffer size */

/** Circular keyboard buffer */
static uint8_t kb_buf[KB_BUF_SIZE];

/** Buffer head pointer (where ISR writes) */
static uint8_t kb_head = 0;

/** Buffer tail pointer (where we read) */
static uint8_t kb_tail = 0;

/** Flag for extended key sequence */
static int extended = 0;

/**
 * PS/2 keyboard scancode to ASCII mapping table.
 * Maps standard PS/2 scancodes to ASCII characters.
 */
static char keymap[128] = {
    0, 27,'1','2','3','4','5','6','7','8','9','0','-','=', '\b',
    '\t','q','w','e','r','t','y','u','i','o','p','[',']','\n',
    0,'a','s','d','f','g','h','j','k','l',';','\'','`',
    0,'\\','z','x','c','v','b','n','m',',','.','/',0,
};

/**
 * Push a scancode into the keyboard buffer.
 * Called by the keyboard ISR handler.
 * 
 * @param sc The scancode from the keyboard controller
 */
void keyboard_push(uint8_t sc) {
    kb_buf[kb_head] = sc;
    kb_head = (kb_head + 1) % KB_BUF_SIZE;
}

/**
 * Retrieve the next character from the keyboard buffer.
 * Processes scancodes into ASCII characters or special key codes.
 * Handles extended key sequences (arrow keys).
 */
int keyboard_getchar(void) {
    if (kb_head == kb_tail)
        return -1;

    uint8_t sc = kb_buf[kb_tail];
    kb_tail = (kb_tail + 1) % KB_BUF_SIZE;

    /* Extended key prefix - set flag and wait for next code */
    if (sc == 0xE0) {
        extended = 1;
        return -1;
    }

    /* Handle extended keys (arrows, etc.) */
    if (extended) {
        extended = 0;

        /* Ignore key release events */
        if (sc & 0x80)
            return -1;

        /* Map extended scancodes to special codes */
        switch (sc) {
            case 0x4B: return -100; /* LEFT ARROW */
            case 0x4D: return -101; /* RIGHT ARROW */
            case 0x48: return -102; /* UP ARROW */
            case 0x50: return -103; /* DOWN ARROW */
        }
        return -1;
    }

    /* Ignore key release events (MSB set) */
    if (sc & 0x80)
        return -1;

    /* Return mapped ASCII character */
    return keymap[sc];
}
