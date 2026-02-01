/**
 * screen.c - VGA text mode display driver
 * 
 * Implements VGA text mode output including:
 * - Character and string output
 * - Cursor positioning and visibility
 * - Screen scrolling and clearing
 * - Command line editing support
 */

#include "screen.h"
#include "io.h"
#include "cmd.h"

#define VGA_WIDTH 80        /**< VGA text mode width in columns */
#define VGA_HEIGHT 25       /**< VGA text mode height in rows */
#define VGA_ADDR 0xB8000    /**< VGA text buffer memory address */

/** Current hardware cursor position */
static int cursor = 0;

/** Position where the command prompt starts */
static int prompt_base = 0;

/** Position where the input ends */
static int input_end = 0;

/**
 * Update the hardware cursor position.
 * Communicates the current cursor position to the VGA controller.
 */
static void update_hw_cursor(void) {
    unsigned short pos = cursor;
    
    /* Set cursor low byte */
    outb(0x3D4, 0x0F);
    outb(0x3D5, (unsigned char)(pos & 0xFF));
    /* Set cursor high byte */
    outb(0x3D4, 0x0E);
    outb(0x3D5, (unsigned char)((pos >> 8) & 0xFF));
}

/**
 * Mark the current cursor position as the command prompt base.
 */
void screen_set_prompt_base(void) {
    prompt_base = cursor;
}

/**
 * Set the input end position for display management.
 */
void screen_set_input_end(int len) {
    input_end = prompt_base + len;
}

/**
 * Clear all text from the current prompt to the end of the line.
 */
void screen_clear_line_from_prompt(void) {
    char* vga = (char*)0xB8000;

    int start = prompt_base;
    int end   = start + 80;   /* One line */

    for (int i = start; i < end; i++) {
        vga[i * 2]     = ' ';
        vga[i * 2 + 1] = 0x07;
    }

    cursor = start;
    update_hw_cursor();
}

/**
 * Scroll the display up by one line if cursor exceeds screen height.
 */
static void scroll_if_needed(void) {
    if (cursor < VGA_WIDTH * VGA_HEIGHT)
        return;

    char* vga = (char*)VGA_ADDR;

    /* Shift all lines up by one */
    for (int i = 0; i < (VGA_HEIGHT - 1) * VGA_WIDTH; i++) {
        vga[i * 2]     = vga[(i + VGA_WIDTH) * 2];
        vga[i * 2 + 1] = vga[(i + VGA_WIDTH) * 2 + 1];
    }

    /* Clear the last line */
    for (int i = (VGA_HEIGHT - 1) * VGA_WIDTH;
         i < VGA_HEIGHT * VGA_WIDTH;
         i++) {
        vga[i * 2]     = ' ';
        vga[i * 2 + 1] = 0x07;
    }

    cursor -= VGA_WIDTH;
}

/**
 * Clear the entire screen and reset cursor to top-left.
 */
void screen_clear(void) {
    char* vga = (char*)VGA_ADDR;
    for (int i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++) {
        vga[i * 2]     = ' ';
        vga[i * 2 + 1] = 0x07;
    }
    cursor = 0;
}

/**
 * Write a single character to the screen at current cursor position.
 */
void screen_putc(char c) {
    char* vga = (char*)VGA_ADDR;

    if (c == '\n') {
        cursor = (cursor / VGA_WIDTH + 1) * VGA_WIDTH;
        scroll_if_needed();
        update_hw_cursor();
        return;
    }

    vga[cursor * 2]     = c;
    vga[cursor * 2 + 1] = 0x0F;
    cursor++;

    scroll_if_needed();
    update_hw_cursor();
}

/**
 * Write a null-terminated string to the screen.
 */
void screen_puts(const char* s) {
    while (*s) screen_putc(*s++);
}

/**
 * Delete the character before the cursor and move cursor left.
 */
void screen_backspace(void) {
    if (cursor == 0) return;

    cursor--;
    char* vga = (char*)0xB8000;
    vga[cursor * 2]     = ' ';
    vga[cursor * 2 + 1] = 0x07;
    update_hw_cursor();
}

/**
 * Disable the hardware text cursor.
 */
void screen_disable_cursor(void) {
    outb(0x3D4, 0x0A);
    outb(0x3D5, 0x20);
}

/**
 * Enable the hardware text cursor (blinking line).
 */
void screen_enable_cursor(void) {
    outb(0x3D4, 0x0A);
    outb(0x3D5, 0x0E);   /* Start scanline */

    outb(0x3D4, 0x0B);
    outb(0x3D5, 0x0F);   /* End scanline */
}

/**
 * Move the cursor one position to the left.
 */
void screen_move_cursor_left(void) {
    if (cursor > prompt_base) {
        cursor--;
        update_hw_cursor();
    }
}

/**
 * Move the cursor one position to the right.
 */
void screen_move_cursor_right(void) {
    if (cursor < input_end) {
        cursor++;
        update_hw_cursor();
    }
}

/**
 * Redraw the command input line from the prompt.
 * Used when editing command text with cursor movement.
 * Clears old characters and updates cursor position.
 */
void screen_redraw_from_prompt(const char* buf) {
    char* vga = (char*)0xB8000;

    int old_end = input_end;     /* Save previous line end */
    int pos = prompt_base;
    int i = 0;

    /* 1. Redraw entire command buffer */
    while (buf[i]) {
        vga[pos * 2]     = buf[i];
        vga[pos * 2 + 1] = 0x0F;
        pos++;
        i++;
    }

    /* 2. Clear remaining old input (important for deletion) */
    for (int j = pos; j < old_end; j++) {
        vga[j * 2]     = ' ';
        vga[j * 2 + 1] = 0x0F;
    }

    /* 3. Update boundaries and cursor position */
    input_end = pos;
    cursor = prompt_base + cmd_cursor_pos();
    update_hw_cursor();
}

/**
 * Display the system banner/welcome message.
 */
void screen_banner(void) {
    screen_puts("MYOS v0.1\n");
    screen_puts("Built by mhmmdyusran\n");
    screen_puts("------------------------------\n\n");
}
