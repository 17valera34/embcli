# embcli — Embedded CLI for Raspberry Pi GPIO

Small, practical CLI utilities for Raspberry Pi (C, libgpiod).  
Control LEDs, read/watch buttons and run a background blinking task. Designed as a compact demo you can show on GitHub.

---

## Quick start

**Prerequisites:**
- Raspberry Pi (or a Linux board with `libgpiod`)
- `libgpiod` installed (package name typically `libgpiod-dev` / `libgpiod2`)
- User with GPIO access (or run with `sudo`)

**Build CLI:**
```bash
make
```

**Run CLI:**
```bash
./cli
```

**Run example scripts (from project root):**
```bash
./basic.sh
./demo_led_watch.sh
./demo_bg.sh
```

---

## Commands (summary)

**LED control**
```text
led <pin> on|off|toggle
Example: led 4 on
```

**Button read/watch**
```text
btn <pin> state|watch
state — single read; watch — continuous (Ctrl+C to stop)
Example: btn 27 watch
```

**Background blink thread**
```text
bg start <pin> <interval_us>  # start background blink thread
bg stop                        # stop it
bg status                      # show state
Example: bg start 4 500000
```

**Other**
```text
help       # list available commands
exit/quit  # exit CLI
```

---

## Examples

- `basic.sh` — short sequence of LED/button commands.  
- `demo_led_watch.sh` — LED + button watch demo.  
- `demo_bg.sh` — start background blink, wait, stop.  

All example scripts are runnable from the repository root. They call `./cli` internally.

---

## Project layout

```
embcli/
├─ cli                (built binary)
├─ basic.sh
├─ demo_led_watch.sh
├─ demo_bg.sh
├─ Makefile
├─ README.md
├─ LICENSE
└─ src/
   ├─ main.c
   ├─ cli.c
   ├─ cli.h
   ├─ command.c
   ├─ command.h
   ├─ gpio.c
   ├─ gpio.h
   ├─ bg_thread.c
   └─ bg_thread.h
```

---

## Notes & tips

- If you see permission errors when accessing GPIO, either run as `sudo` or add your user to the `gpio` group.  
- The code is minimal on purpose — intended as a portfolio/demo for embedded/Linux GPIO utilities.  
- Before publishing, replace the placeholder copyright/author in LICENSE.
