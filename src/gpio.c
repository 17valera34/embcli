#include "gpio.h"

static struct gpio_ctx ctx;
static struct gpio_pin led4, led17, btn27;

static struct gpio_pin *p_led4 = NULL;
static struct gpio_pin *p_led17 = NULL;
static struct gpio_pin *p_btn27 = NULL;

struct gpio_pin *get_led4(void)
{
  return p_led4;
}

struct gpio_pin *get_led17(void)
{
  return p_led17;
}

struct gpio_pin *get_btn27(void)
{
  return p_btn27;
}

int init_dev_pin(void)
{
  if(gpio_init(&ctx) < 0)
  {
     return 1;
  }

  if(gpio_output(&ctx, &led4, 4) < 0)
  {
    return 1;
  }

  if(gpio_output(&ctx, &led17, 17) < 0)
  {
    return 1;
  }

  if(gpio_input(&ctx, &btn27, 27) < 0)
  {
    return 1;
  }

  p_led4 = &led4;
  p_led17 = &led17;
  p_btn27 = &btn27;

  return 0;
}

void gpio_shutdown(void)
{
    gpio_cleanup(get_led4());
    gpio_cleanup(get_led17());
    gpio_cleanup(get_btn27());
    gpio_close(&ctx);
}


int gpio_init(struct gpio_ctx *ctx)
{
  if(!ctx)
  {
    return -1;
  }

  ctx->chip = gpiod_chip_open("/dev/gpiochip0");

  if(!ctx->chip)
  {
    perror("gpiod_chip_open");
    return -1;
  }

  return 0;
}

int gpio_output(struct gpio_ctx *ctx, struct gpio_pin *p, uint8_t pin)
{
  if(!ctx || !ctx->chip || !p)
  {
    return -1;
  }

  p->line = gpiod_chip_get_line(ctx->chip, pin);
  if(!p->line)
  {
    perror("gpiod_chip_get_line");
    return -1;
  }

  if(gpiod_line_request_output(p->line, "my_app", 0) < 0)
  {
    perror("gpio_line_request_output");
    p->line = NULL;
    return -1;
  }

  return 0;
}

int gpio_input(struct gpio_ctx *ctx, struct gpio_pin *p, uint8_t pin)
{
  if(!ctx || !ctx->chip || !p)
  {
    return -1;
  }

  p->line = gpiod_chip_get_line(ctx->chip, pin);
  if(!p->line)
  {
    perror("gpiod_chip_get_line");
    return -1;
  }

  if(gpiod_line_request_input_flags(p->line, "my_app", GPIOD_LINE_REQUEST_FLAG_BIAS_PULL_UP) < 0)
  {
    perror("gpiod_line_request_input");
    p->line = NULL;
    return -1;
  }

  return 0;
}

void gpio_set(struct gpio_pin *p, int val)
{
  if(p && p->line)
  {
    gpiod_line_set_value(p->line, val ? 1 : 0);
  }
}

int gpio_get(struct gpio_pin *p)
{
  if(!p || !p->line)
  {
    return -1;
  }

  int val = gpiod_line_get_value(p->line);
  if(val < 0)
  {
    perror("gpiod_line_get_value");
  }

  return val;
}

void gpio_cleanup(struct gpio_pin *p)
{
  if(p && p->line)
  {
    gpiod_line_release(p->line);
    p->line = NULL;
  }
}

void gpio_close(struct gpio_ctx *ctx)
{
  if(ctx && ctx->chip)
  {
    gpiod_chip_close(ctx->chip);
  }
}

