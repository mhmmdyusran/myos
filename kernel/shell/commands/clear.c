/**
 * clear.c - Clear screen command implementation
 * 
 * Clears the display buffer and re-initializes the screen
 * with the banner message.
 */

#include "../../screen.h"

/**
 * Clear the screen and display the system banner.
 * Useful for cleaning up the terminal display.
 * 
 * @param args Unused command arguments
 */
void cmd_clear(const char* args) {
    screen_clear();
    screen_banner();
}
