/*
 * command.h — Command definitions and prototypes for embcli project
 *
 * This header defines the structures and functions used for CLI command handling:
 *  - LED control
 *  - Button monitoring
 *  - Background task control
 *  - Help output
 *
 * Each command is represented by a structure linking a name, description, and handler function.
 *
 * Part of embcli project (c) 2025
 * License: MIT
 */

#ifndef COMMAND_H
#define COMMAND_H

#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include "gpio.h"

/* ================================
 *  Command table entry
 * ================================
 * Represents one CLI command:
 *   name  — command keyword (e.g., "led")
 *   desc  — short text shown in "help"
 *   handler — function that executes the command
 */
struct command
{
  const char *name;
  const char *desc;
  void (*handler)(int argc, char *argv[]);
};

/* ================================
 *  LED mapping
 * ================================
 * Maps LED GPIO numbers to gpio_pin structures.
 * Used for quick lookup when handling LED commands.
 */
struct led_map
{
  int pin_num;
  struct gpio_pin *pin;
};

/* ================================
 *  Button mapping
 * ================================
 * Maps button GPIO numbers to gpio_pin structures.
 * Used for reading or watching button states.
 */
struct btn_map
{
  int pin_num;
  struct gpio_pin *pin;
};

/* ================================
 *  Command handlers
 * ================================
 * These functions implement the behavior of each CLI command.
 */
void cmd_led(int argc, char *argv[]);
void cmd_btn(int argc, char *argv[]);
void cmd_help(int argc, char *argv[]);
void cmd_bg(int argc, char *argv[]);

/* ================================
 *  Command table helpers
 * ================================
 * Used to get access to the internal command list.
 */
int cmd_count(void);
const struct command *get_table(void);

#endif /* COMMAND_H */
