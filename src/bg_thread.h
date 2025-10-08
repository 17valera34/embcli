/*
 * bg_thread.h — Background LED blinking thread interface
 *
 * Provides functions to start, stop and check the status
 * of a background task that toggles an LED using POSIX threads.
 *
 * Part of embcli project (c) 2025
 * License: MIT
 */

#ifndef BG_THREAD_H
#define BG_THREAD_H

#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include "gpio.h"

/* Structure representing background thread state */
struct bg_thread
{
    volatile int running;      /* 1 = thread running, 0 = stopped */
    int led_pin;               /* LED GPIO pin number */
    unsigned int interval_us;  /* Blink interval in microseconds */
};

/* Start background LED blinking */
void bg_start(int pin, unsigned int interval_us);

/* Stop background blinking */
void bg_stop(void);

/* Show current background thread status */
void bg_status(void);

#endif /* BG_THREAD_H */
