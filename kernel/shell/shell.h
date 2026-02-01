#pragma once

/**
 * shell.h - Shell interface and command handling
 * 
 * Provides the main shell functionality for processing user input
 * and executing commands.
 */

/**
 * Initialize the shell and display the initial prompt.
 */
void shell_start(void);

/**
 * Process a single character input from the user.
 * Handles special keys like arrows, backspace, and enter.
 * 
 * @param ch The character code to process
 */
void shell_handle_input(int ch);

/**
 * Parse and execute a command line.
 * 
 * @param line The command line string to execute
 */
void shell_handle_line(const char* line);
