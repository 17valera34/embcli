#ifndef GPIO_H
#define GPIO_H

#include <stdio.h>
#include <stdint.h>
#include "gpiod.h"

// GPIO context: holds the open GPIO chip
struct gpio_ctx
{
  struct gpiod_chip *chip;
};

// GPIO pin: represents a single line in a chip
struct gpio_pin
{
  struct gpiod_line *line;
};

// Initialize GPIO context (open /dev/gpiochip0)
// Returns 0 on success, -1 on error
int gpio_init(struct gpio_ctx *ctx);

// Configure GPIO pin as output
// Returns 0 on success, -1 on error
int gpio_output(struct gpio_ctx *ctx, struct gpio_pin *p, uint8_t pin);

// Configure GPIO pin as input with pull-up
// Returns 0 on success, -1 on error
int gpio_input(struct gpio_ctx *ctx, struct gpio_pin *p, uint8_t pin);

// Set GPIO pin value (0 or 1)
void gpio_set(struct gpio_pin *p, int val);

// Read GPIO pin value (0 or 1), returns -1 on error
int gpio_get(struct gpio_pin *p);

// Release GPIO line
void gpio_cleanup(struct gpio_pin *p);

// Close GPIO chip
void gpio_close(struct gpio_ctx *ctx);

// Initialize predefined device pins (LEDs and button)
// Returns 0 on success, 1 on failure
int init_dev_pin(void);

// Shutdown all device pins and close chip
void gpio_shutdown(void);

// Get pointer to LED4 pin
struct gpio_pin *get_led4(void);

// Get pointer to LED17 pin
struct gpio_pin *get_led17(void);

// Get pointer to Button27 pin
struct gpio_pin *get_btn27(void);

#endif
