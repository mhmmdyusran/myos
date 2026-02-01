#pragma once
#include <stdint.h>

/**
 * screen.h - VGA screen management
 * 
 * Provides functions for text mode VGA display control including
 * cursor management, text output, and input prompts.
 */

/**
 * Clear the entire screen and reset cursor to top-left.
 */
void screen_clear(void);

/**
 * Write a single character to the screen at current cursor position.
 * Handles newline characters by moving to the next line.
 * 
 * @param c Character to display
 */
void screen_putc(char c);

/**
 * Write a null-terminated string to the screen.
 * 
 * @param s Pointer to the string to display
 */
void screen_puts(const char* s);

/**
 * Display the system banner/welcome message.
 */
void screen_banner(void);

/**
 * Delete the character before the cursor and move cursor left.
 */
void screen_backspace(void);

/**
 * Enable the hardware text cursor (blinking line).
 */
void screen_enable_cursor(void);

/**
 * Disable the hardware text cursor.
 */
void screen_disable_cursor(void);

/**
 * Mark the current cursor position as the command prompt base.
 * Used for shell input to track where the prompt ends.
 */
void screen_set_prompt_base(void);

/**
 * Move the cursor one position to the left.
 */
void screen_move_cursor_left(void);

/**
 * Move the cursor one position to the right.
 */
void screen_move_cursor_right(void);

/**
 * Clear all text from the current prompt to the end of the line.
 */
void screen_clear_line_from_prompt(void);

/**
 * Set the input end position for display management.
 * 
 * @param len Number of characters in the current input
 */
void screen_set_input_end(int len);

/**
 * Redraw the command input line from the prompt.
 * Used when editing command text with cursor movement.
 * 
 * @param buf The command buffer to display
 */
void screen_redraw_from_prompt(const char* buf);
