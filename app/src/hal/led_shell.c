#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <zephyr/shell/shell.h>

#include "hal/led.h"

static int led_shell_cmd(const struct shell* shell, size_t argc, char** argv) {
  if (argc < 2) {
    shell_print(shell, "Usage: led <on|off|blink_fast|blink_med|blink_low> [r g b] [duration_ms]");
    return -EINVAL;
  }

  led_mode_t mode;
  if (!strcmp(argv[1], "on"))
    mode = LED_MODE_ON;
  else if (!strcmp(argv[1], "off"))
    mode = LED_MODE_OFF;
  else if (!strcmp(argv[1], "blink_fast"))
    mode = LED_MODE_BLINK_FAST;
  else if (!strcmp(argv[1], "blink_med"))
    mode = LED_MODE_BLINK_MED;
  else if (!strcmp(argv[1], "blink_low"))
    mode = LED_MODE_BLINK_LOW;
  else {
    shell_print(shell, "Invalid mode");
    return -EINVAL;
  }

  struct led_rgb color = LED_COLOR_WHITE;  // default color
  if (argc >= 3) {
    if (strcmp(argv[2], "white") == 0) {
      color = LED_COLOR_WHITE;
    } else if (strcmp(argv[2], "red") == 0) {
      color = LED_COLOR_RED;
    } else if (strcmp(argv[2], "green") == 0) {
      color = LED_COLOR_GREEN;
    } else if (strcmp(argv[2], "blue") == 0) {
      color = LED_COLOR_BLUE;
    } else if (strcmp(argv[2], "off") == 0 || strcmp(argv[2], "black") == 0) {
      color = LED_COLOR_OFF;
    }
  }

  k_timeout_t duration = K_FOREVER;
  if (argc >= 4) {
    duration = K_MSEC((uint32_t)strtoul(argv[3], NULL, 10));
  }

  set_led_mode(mode, color, duration);
  shell_print(shell, "LED mode set: %s, color: %d %d %d, duration: %u", argv[1], (int)color.r, (int)color.g,
              (int)color.b, (unsigned int)duration.ticks);
  return 0;
}

SHELL_CMD_ARG_REGISTER(led, NULL, "LED control: led <mode> [r g b] [duration_ms]", led_shell_cmd, 2, 4);
