#pragma once

/**
 * Shell command declarations.
 * This header file exports all available shell commands.
 */

/**
 * Display help information for all available commands.
 * @param args Command arguments (unused)
 */
void cmd_help(const char* args);

/**
 * Clear the screen and display the banner.
 * @param args Command arguments (unused)
 */
void cmd_clear(const char* args);

/**
 * Echo the provided arguments to the screen.
 * @param args Text to be echoed
 */
void cmd_echo(const char* args);
