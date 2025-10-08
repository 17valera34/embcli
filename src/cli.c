/*
 * cli.c — Command Line Interface implementation for embcli project
 *
 * This file implements the main interactive CLI loop.
 * It reads user input, parses commands and arguments, and executes
 * the corresponding handler functions from the command table.
 *
 * Features:
 *  - Simple input parsing using strtok()
 *  - Command lookup via table from command.c
 *  - Graceful exit with "exit" or "quit"
 *  - Error messages for invalid or unknown commands
 *
 * Part of embcli project (c) 2025
 * License: MIT
 */

#include "cli.h"
#include "command.h"
#include "gpio.h"

#define MAX_ARGC  8   /* Maximum number of arguments per command */

static const struct command *cmd;  /* Pointer to command table */

/*
 * cli_run() — Main CLI loop.
 *
 * Continuously waits for user input, parses it into tokens,
 * finds a matching command, and calls its handler.
 *
 * Returns:
 *   0 — when CLI exits normally
 */
int cli_run(void)
{
  cmd = get_table();  /* Get pointer to global command table */

  while (1)
  {
    printf("\nEnter> ");

    char line[128];
    if (!fgets(line, sizeof(line), stdin))
    {
      perror("fgets");
      break;
    }

    /* Skip empty lines */
    if (line[0] == '\n')
      continue;

    /* Remove newline character */
    line[strcspn(line, "\n")] = '\0';

    /* Exit command */
    if (strcmp(line, "exit") == 0 || strcmp(line, "quit") == 0)
    {
      printf("Bye CLI.\n");
      break;
    }

    /* Split input into tokens */
    char *argvn[MAX_ARGC];
    char *delims = " =\t\n";
    int argcn = 0;
    char *token = strtok(line, delims);

    while (token != NULL && argcn < MAX_ARGC)
    {
      argvn[argcn] = token;
      token = strtok(NULL, delims);
      argcn++;
    }

    argvn[argcn] = NULL;

    /* Search for matching command */
    int count = cmd_count();
    int found = 0;

    for (int i = 0; i < count; i++)
    {
      if (strcmp(argvn[0], cmd[i].name) == 0)
      {
        cmd[i].handler(argcn, argvn);
        found = 1;
        break;
      }
    }

    if (!found)
    {
      printf("Unknown command\n");
    }
  }

  return 0;
}


