#pragma once

/**
 * cmd_table.h - Shell command table definition
 * 
 * Defines the command function type and command table structure.
 */

/**
 * Command function prototype.
 * All shell commands follow this signature.
 * 
 * @param args Command arguments as a string
 */
typedef void (*cmd_func_t)(const char* args);

/**
 * Shell command entry.
 * Represents a single command with its name, description, and handler.
 */
struct shell_cmd {
    const char* name;   /**< Command name */
    const char* desc;   /**< Brief description of the command */
    cmd_func_t  func;   /**< Function pointer to command handler */
};

/** Array of all available shell commands */
extern struct shell_cmd shell_commands[];

/** Total number of commands in the command table */
extern int shell_command_count;
