/**
 * cmd.c - Command buffer implementation
 * 
 * Implements a dynamic command buffer with support for in-line editing,
 * including cursor movement and character insertion/deletion.
 */

#include "cmd.h"

/** Command input buffer */
static char buf[CMD_BUF_SIZE];

/** Current length of command in buffer */
static int len = 0;

/** Current cursor position in buffer */
static int cursor_pos = 0;

/**
 * Get the current length of the command buffer.
 */
int cmd_length(void) {
    return len;
}

/**
 * Get the current cursor position within the buffer.
 */
int cmd_cursor_pos(void) {
    return cursor_pos;
}

/**
 * Get a pointer to the command buffer data.
 */
const char* cmd_data(void) {
    return buf;
}

/**
 * Reset the command buffer to empty state.
 */
void cmd_reset(void) {
    len = 0;
    cursor_pos = 0;
    buf[0] = 0;
}

/**
 * Insert a character at the current cursor position.
 * Shifts all characters to the right of the cursor forward.
 */
int cmd_push(char c) {
    if (len >= CMD_BUF_SIZE - 1)
        return 0;

    /* Shift all characters from cursor position to the right */
    for (int i = len; i >= cursor_pos; i--) {
        buf[i + 1] = buf[i];
    }

    buf[cursor_pos] = c;
    cursor_pos++;
    len++;
    buf[len] = 0;   /* null terminator */

    return 1;
}

/**
 * Delete the character before the cursor position.
 * Shifts all characters to the right of cursor position to the left.
 */
void cmd_pop(void) {
    if (cursor_pos == 0)
        return;

    /* Shift all characters from cursor position to the left */
    for (int i = cursor_pos - 1; i < len; i++) {
        buf[i] = buf[i + 1];
    }

    cursor_pos--;
    len--;
    buf[len] = 0;   /* null terminator */
}

/**
 * Move cursor one position to the left.
 */
void cmd_move_left(void) {
    if (cursor_pos > 0)
        cursor_pos--;
}

/**
 * Move cursor one position to the right.
 */
void cmd_move_right(void) {
    if (cursor_pos < len)
        cursor_pos++;
}
