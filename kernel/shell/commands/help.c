/**
 * help.c - Help command implementation
 * 
 * Displays information about all available shell commands.
 */

#include "../cmd_table.h"
#include "../../screen.h"

/**
 * Display all available commands with their descriptions.
 * Iterates through the command table and prints each command
 * along with its corresponding description.
 * 
 * @param args Unused command arguments
 */
void cmd_help(const char* args) {
    for (int i = 0; i < shell_command_count; i++) {
        screen_puts(shell_commands[i].name);
        screen_puts(" - ");
        screen_puts(shell_commands[i].desc);
        screen_putc('\n');
    }
}
