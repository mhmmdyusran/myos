#pragma once

/**
 * cmd.h - Command buffer management
 * 
 * Provides a circular buffer for storing and manipulating command line input.
 * Supports cursor positioning for in-line editing.
 */

#define CMD_BUF_SIZE 128  /**< Maximum command buffer size */

/**
 * Get the current length of the command buffer.
 * @return Number of characters in the buffer
 */
int cmd_length(void);

/**
 * Get the current cursor position within the buffer.
 * @return Cursor position (0 = start)
 */
int cmd_cursor_pos(void);

/**
 * Get a pointer to the command buffer data.
 * @return Pointer to null-terminated command string
 */
const char* cmd_data(void);

/**
 * Reset the command buffer to empty state.
 */
void cmd_reset(void);

/**
 * Insert a character at the current cursor position.
 * @param c Character to insert
 * @return 1 if successful, 0 if buffer is full
 */
int cmd_push(char c);

/**
 * Delete the character before the cursor position.
 */
void cmd_pop(void);

/**
 * Move cursor one position to the left.
 */
void cmd_move_left(void);

/**
 * Move cursor one position to the right.
 */
void cmd_move_right(void);
