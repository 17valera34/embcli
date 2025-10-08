#include "command.h"
#include "gpio.h"
#include "bg_thread.h"

/*
 * Command table — maps command names to handler functions.
 * Each command has:
 *  - name  — command keyword
 *  - desc  — short description
 *  - func  — function that handles it
 */
static const struct command cmd[] =
{
  {"led", "Control LEDs: led <pin> on|off|toggle", cmd_led},
  {"btn", "Read or watch buttons: btn <pin> state|watch (Ctrl+C to stop)", cmd_btn},
  {"help", "Show this help", cmd_help},
  {"bg", "Background thread: bg start|stop|status", cmd_bg}
};

/* LED map — maps LED pin numbers to gpio_pin pointers */
static struct led_map leds[] =
{
  {4, NULL},
  {17, NULL}
};

/* Initializes LED map by assigning real GPIO pins */
static void init_led_map(void)
{
  leds[0].pin = get_led4();
  leds[1].pin = get_led17();
}

/* Button map — currently supports one button on pin 27 */
static struct btn_map btns[] =
{
  {27, NULL}
};

/* Initializes button map */
static void init_btn_map(void)
{
  btns[0].pin = get_btn27();
}

/* Global flag used to handle Ctrl+C interruption during "btn watch" */
static volatile sig_atomic_t stop = 0;

/* Signal handler to stop watching loop on Ctrl+C */
static void handle_sigint(int sig)
{
  (void)sig;
  stop = 1;
}

/* ================================
 *  LED COMMAND IMPLEMENTATION
 * ================================ */
void cmd_led(int argc, char *argv[])
{
  if(argc < 3)
  {
    printf("Usage: %s <pin> <on|off|toggle>\n", argv[0]);
    return;
  }

  /* Initialize LED map only once */
  static int initialized = 0;
  if(!initialized)
  {
    init_led_map();
    initialized = 1;
  }

  /* Parse pin number */
  char *end;
  long x = strtol(argv[1], &end, 10);
  if(argv[1] == end || *end != '\0' || x < 0)
  {
    printf("Invalid pin number %s\n", argv[1]);
    return;
  }

  /* Find LED pin by number */
  struct gpio_pin *led = NULL;
  for(size_t i = 0; i < sizeof(leds) / sizeof(leds[0]); i++)
  {
    if(leds[i].pin_num == x)
    {
      led = leds[i].pin;
      break;
    }
  }

  if(!led)
  {
    printf("Unknown LED pin: %ld\n", x);
    return;
  }

  /* Execute LED command */
  if(strcmp(argv[2], "on") == 0 || strcmp(argv[2], "off") == 0)
  {
    gpio_set(led, strcmp(argv[2], "on") == 0 ? 1 : 0);
    printf("LED %ld: %s\n", x, strcmp(argv[2], "on") == 0 ? "ON" : "OFF");
  }
  else if(strcmp(argv[2], "toggle") == 0)
  {
    int val = gpio_get(led);
    if(val >= 0)
    {
      gpio_set(led, !val);
    }
    else
    {
      printf("Error reading LED state\n");
    }
  }
  else
  {
    printf("Invalid command %s (use 'on', 'off', or 'toggle')\n", argv[2]);
  }
}

/* ================================
 *  BUTTON COMMAND IMPLEMENTATION
 * ================================ */
void cmd_btn(int argc, char *argv[])
{
  if(argc < 3)
  {
    printf("Usage: %s <pin> <state|watch>\n", argv[0]);
    return;
  }

  /* Initialize button map once */
  static int initialized = 0;
  if(!initialized)
  {
    init_btn_map();
    initialized = 1;
  }

  /* Parse pin number */
  char *end;
  long x = strtol(argv[1], &end, 10);
  if(argv[1] == end || *end != '\0' || x < 0)
  {
    printf("Invalid pin number %s\n", argv[1]);
    return;
  }

  /* Find button by pin number */
  struct gpio_pin *btn = NULL;
  for(size_t i = 0; i < sizeof(btns) / sizeof(btns[0]); i++)
  {
    if(btns[i].pin_num == x)
    {
      btn = btns[i].pin;
      break;
    }
  }

  if(!btn)
  {
    printf("Unknown button pin: %ld\n", x);
    return;
  }

  /* Handle 'state' command */
  if(strcmp(argv[2], "state") == 0)
  {
    int val = gpio_get(btn);
    if(val < 0)
    {
      printf("Error reading button\n");
      return;
    }

    printf("Button %ld: %s\n", x, val ? "HIGH (not pressed)" : "LOW (pressed)");
  }
  /* Handle 'watch' command — continuously monitor button */
  else if(strcmp(argv[2], "watch") == 0)
  {
    int prev = -1;
    signal(SIGINT, handle_sigint);
    stop = 0;

    while(!stop)
    {
      int val = gpio_get(btn);
      if(val < 0)
      {
        perror("gpio_get");
        break;
      }

      if(val != prev)
      {
        printf("State: %s\n", val ? "HIGH" : "LOW");
        fflush(stdout);
        prev = val;
      }

      usleep(200000);  // Poll every 200 ms
    }
  }
}

/* ================================
 *  HELP COMMAND
 * ================================ */
void cmd_help(int argc, char *argv[])
{
  (void)argc; (void)argv;

  printf("Available commands:\n");
  for(int i = 0; i < cmd_count(); i++)
  {
    printf("  %s - %s\n", get_table()[i].name, get_table()[i].desc);
  }
}

/* Returns total number of commands */
int cmd_count(void)
{
  return (sizeof(cmd) / sizeof(cmd[0]));
}

/* Returns pointer to command table */
const struct command *get_table(void)
{
  return cmd;
}

/* ================================
 *  BACKGROUND THREAD COMMANDS
 * ================================ */
void cmd_bg(int argc, char *argv[])
{
  if(argc < 2)
  {
    printf("Usage: bg <start|stop|status> [pin] [interval_us]\n");
    return;
  }

  if(strcmp(argv[1], "start") == 0)
  {
    if(argc < 4)
    {
      printf("Usage: bg start <pin> <interval_us>\n");
      return;
    }

    /* Parse pin and interval */
    char *end;
    long n_pin = strtol(argv[2], &end, 10);
    if(argv[2] == end)
    {
      printf("Invalid pin: %s\n", argv[2]);
      return;
    }

    long t_interval = strtol(argv[3], &end, 10);
    if(argv[3] == end)
    {
      printf("Invalid interval: %s\n", argv[3]);
      return;
    }

    bg_start(n_pin, t_interval);
  }
  else if(strcmp(argv[1], "stop") == 0)
  {
    bg_stop();
  }
  else if(strcmp(argv[1], "status") == 0)
  {
    bg_status();
  }
  else
  {
    printf("Unknown option: %s\n", argv[1]);
  }
}
