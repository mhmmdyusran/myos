/**
 * shell.c - Shell implementation
 * 
 * Implements command-line shell functionality including:
 * - Command input handling
 * - Command parsing and execution
 * - Cursor movement and editing
 */

#include "shell.h"
#include "cmd_table.h"
#include "../screen.h"
#include "../cmd.h"
#include "../string.h"

/**
 * Display the shell prompt symbol.
 */
static void print_prompt(void) {
    screen_puts("> ");
    screen_set_prompt_base();
    screen_set_input_end(0);
}

/**
 * Initialize the shell and display the initial prompt.
 */
void shell_start(void) {
    cmd_reset();
    print_prompt();
}

/**
 * Parse and execute a command from the provided input line.
 * 
 * Extracts the command name, searches the command table, and executes
 * the corresponding function with the remaining arguments.
 * 
 * @param line The command line string to parse and execute
 */
void shell_handle_line(const char* line) {
    if (!line || line[0] == 0)
        return;

    /* Find the end of the command name */
    int cmd_len = 0;
    while (line[cmd_len] && line[cmd_len] != ' ')
        cmd_len++;

    /* Search command table */
    for (int i = 0; i < shell_command_count; i++) {
        /* Compare command name */
        int j = 0;
        while (shell_commands[i].name[j] &&
               shell_commands[i].name[j] == line[j]) {
            j++;
        }

        /* Execute if command matches */
        if (j == cmd_len && shell_commands[i].name[j] == 0) {
            /* Skip whitespace before arguments */
            const char* args = line + cmd_len;
            while (*args == ' ')
                args++;

            shell_commands[i].func(args);
            return;
        }
    }

    screen_puts("command not found\n");
}

/**
 * Handle a single character of input from the keyboard.
 * 
 * Supports the following special keys:
 * - LEFT ARROW (-100): Move cursor left
 * - RIGHT ARROW (-101): Move cursor right
 * - BACKSPACE (\b): Delete character before cursor
 * - ENTER (\n): Execute command
 * - Other characters: Add to command buffer
 * 
 * @param ch The input character code
 */
void shell_handle_input(int ch) {
    /* LEFT ARROW */
    if (ch == -100) {
        cmd_move_left();
        screen_move_cursor_left();
        return;
    }

    /* RIGHT ARROW */
    if (ch == -101) {
        cmd_move_right();
        screen_move_cursor_right();
        return;
    }

    /* BACKSPACE */
    if (ch == '\b') {
        if (cmd_length() > 0) {
            cmd_pop();
            screen_backspace();
            screen_set_input_end(cmd_length());
        }
        return;
    }

    /* ENTER - Execute command */
    if (ch == '\n') {
        screen_putc('\n');
        shell_handle_line(cmd_data());
        cmd_reset();
        print_prompt();
        return;
    }

    /* Regular character - Add to buffer */
    if (cmd_push((char)ch)) {
        screen_redraw_from_prompt(cmd_data());
    }
}


