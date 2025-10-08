/*
 * cli.h — Command Line Interface header for embcli project
 *
 * Declares the main entry point for the CLI loop.
 * The CLI reads user commands, parses arguments, and dispatches
 * them to the corresponding handler functions defined in command.c.
 *
 * Part of embcli project (c) 2025
 * License: MIT
 */

#ifndef CLI_H
#define CLI_H

#include <stdio.h>
#include <string.h>

/*
 * cli_run()
 *
 * Starts the interactive command-line interface.
 * The function enters an infinite loop waiting for user input,
 * interprets commands, and executes registered handlers.
 *
 * Returns:
 *   0 — when CLI exits normally ("exit" or "quit")
 */
int cli_run(void);

#endif /* CLI_H */

