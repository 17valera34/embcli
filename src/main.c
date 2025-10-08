/*
 * main.c — Entry point for embcli application
 *
 * Initializes GPIO devices, runs the command-line interface (CLI),
 * and shuts down GPIO safely on exit.
 *
 * Part of embcli project (c) 2025
 * License: MIT
 */

#include <stdio.h>
#include "cli.h"
#include "gpio.h"

int main(void)
{
    /* Initialize GPIO pins and devices */
    if (init_dev_pin() != 0)
    {
        fprintf(stderr, "Failed to initialize GPIO devices.\n");
        return 1;
    }

    /* Run the interactive CLI loop */
    if (cli_run() < 0)
    {
        fprintf(stderr, "CLI terminated with error.\n");
        gpio_shutdown();
        return 1;
    }

    /* Cleanup GPIO before exiting */
    gpio_shutdown();

    return 0;
}

