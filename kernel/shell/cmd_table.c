/**
 * cmd_table.c - Shell command table implementation
 * 
 * Defines the shell command table with all available commands
 * and their associated handlers.
 */

#include "cmd_table.h"
#include "commands/commands.h"

/**
 * Command table array.
 * Maps command names and descriptions to their handler functions.
 */
struct shell_cmd shell_commands[] = {
    { "help",  "show this help",  cmd_help  },
    { "clear", "clear screen",    cmd_clear },
    { "echo",  "print arguments", cmd_echo  },
};

/**
 * Total number of commands in the command table.
 * Calculated at compile time using sizeof.
 */
int shell_command_count =
    sizeof(shell_commands) / sizeof(shell_commands[0]);
