/**
 * echo.c - Echo command implementation
 * 
 * Displays the provided arguments on the screen.
 */

#include "../../screen.h"

/**
 * Print the provided arguments followed by a newline.
 * Similar to the standard Unix echo command.
 * 
 * @param args Text to be printed on screen
 */
void cmd_echo(const char* args) {
    screen_puts(args);
    screen_putc('\n');
}
