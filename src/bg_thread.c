/*
 * bg_thread.c — Background LED blinking thread for embcli project
 *
 * This module provides a background task that toggles an LED
 * at a specified interval using POSIX threads.
 * It is controlled through CLI commands:
 *   bg start <pin> <interval_us>
 *   bg stop
 *   bg status
 *
 * Part of embcli project (c) 2025
 * License: MIT
 */

#include "bg_thread.h"

/* Global background thread state */
struct bg_thread bg = {0, 0, 500000};
static pthread_t bg_thread_handle;

/*
 * bg_thread_func()
 *
 * Thread entry point.
 * Blinks the specified LED until bg.running becomes 0.
 */
static void *bg_thread_func(void *arg)
{
    struct bg_thread *bg = (struct bg_thread *)arg;

    struct gpio_pin *led = NULL;
    if (bg->led_pin == 4)
        led = get_led4();
    else if (bg->led_pin == 17)
        led = get_led17();

    if (!led)
        return NULL;

    while (bg->running)
    {
        gpio_set(led, 1);
        usleep(bg->interval_us);
        gpio_set(led, 0);
        usleep(bg->interval_us);
    }

    return NULL;
}

/*
 * bg_start()
 *
 * Starts the background blinking thread for the given LED pin
 * and delay interval (in microseconds).
 */
void bg_start(int pin, unsigned int interval_us)
{
    if (bg.running)
    {
        printf("Background thread already running\n");
        return;
    }

    bg.led_pin = pin;
    bg.interval_us = interval_us;
    bg.running = 1;

    pthread_create(&bg_thread_handle, NULL, bg_thread_func, &bg);
    printf("Background thread started\n");
}

/*
 * bg_stop()
 *
 * Stops the background blinking thread and waits for it to finish.
 */
void bg_stop(void)
{
    if (!bg.running)
        return;

    bg.running = 0;
    pthread_join(bg_thread_handle, NULL);

    printf("Background thread stopped\n");
}

/*
 * bg_status()
 *
 * Prints current background thread state (running/stopped).
 */
void bg_status(void)
{
    printf("Background thread is %s\n", bg.running ? "running" : "stopped");
}
