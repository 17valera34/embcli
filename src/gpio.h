#ifndef GPIO_H
#define GPIO_H

#include <stdio.h>
#include <stdint.h>
#include "gpiod.h"

struct gpio_ctx
{
  struct gpiod_chip *chip;
};

struct gpio_pin
{
  struct gpiod_line *line;
};

int gpio_init(struct gpio_ctx *ctx);
int gpio_output(struct gpio_ctx *ctx, struct gpio_pin *p, uint8_t pin);
int gpio_input(struct gpio_ctx *ctx, struct gpio_pin *p, uint8_t pin);
void gpio_set(struct gpio_pin *p, int val);
int gpio_get(struct gpio_pin *p);
void gpio_cleanup(struct gpio_pin *p);
void gpio_close(struct gpio_ctx *ctx);
int init_dev_pin(void);
void gpio_shutdown(void);
struct gpio_pin *get_led4(void);
struct gpio_pin *get_led17(void);
struct gpio_pin *get_btn27(void);

#endif