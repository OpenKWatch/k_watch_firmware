#ifndef LED_H
#define LED_H

#include <stdint.h>
#include <zephyr/drivers/led_strip.h>
#include <zephyr/kernel.h>

static inline struct led_rgb make_led_color(uint8_t r, uint8_t g, uint8_t b) { return (struct led_rgb){r, g, b}; }
#define LED_COLOR_RED make_led_color(0x20, 0x00, 0x00)
#define LED_COLOR_GREEN make_led_color(0x00, 0x20, 0x00)
#define LED_COLOR_BLUE make_led_color(0x00, 0x00, 0x20)
#define LED_COLOR_WHITE make_led_color(0x20, 0x20, 0x20)
#define LED_COLOR_OFF make_led_color(0x00, 0x00, 0x00)

typedef enum { LED_MODE_OFF = 0, LED_MODE_ON, LED_MODE_BLINK_FAST, LED_MODE_BLINK_MED, LED_MODE_BLINK_LOW } led_mode_t;

int led_init(void);
int set_led_mode(led_mode_t mode, struct led_rgb color, k_timeout_t duration_ms);

#endif /* LED_H */
