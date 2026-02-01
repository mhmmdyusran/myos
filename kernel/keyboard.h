#pragma once

/**
 * keyboard.h - PS/2 keyboard input
 * 
 * Provides keyboard input handling for the kernel.
 */

/**
 * Retrieve the next character from the keyboard buffer.
 * 
 * Special return codes for extended keys:
 * - -100: LEFT ARROW key
 * - -101: RIGHT ARROW key
 * - -102: UP ARROW key
 * - -103: DOWN ARROW key
 * - -1: No character available or extended key prefix
 * 
 * @return ASCII character code or special key code, -1 if buffer empty
 */
int keyboard_getchar(void);