#include "hal/led.h"

#include <zephyr/device.h>
#include <zephyr/drivers/led_strip.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(led);

#define STRIP_NODE DT_ALIAS(led_strip)
#define STRIP_NUM_PIXELS 1
#define LED_BRIGHTNESS 0x20
#define LED_PULSE_DEFAULT_MS 200

struct led_service {
  struct k_timer timer;
  struct k_timer timeout_timer;
  struct k_work work;
  led_mode_t mode;
  struct led_rgb color;
  uint32_t pulse_ms;
  k_timeout_t duration_ms;
  bool led_on;
  const struct device* strip;
};

static struct led_service led_srv;
static struct led_rgb pixels[STRIP_NUM_PIXELS];

static void led_update(bool on) {
  if (!device_is_ready(led_srv.strip)) return;
  pixels[0] = on ? led_srv.color : (struct led_rgb){0, 0, 0};
  led_strip_update_rgb(led_srv.strip, pixels, STRIP_NUM_PIXELS);
}

static void led_work_handler(struct k_work* work) { led_update(led_srv.led_on); }

static void led_timer_handler(struct k_timer* timer) {
  switch (led_srv.mode) {
    case LED_MODE_ON:
      led_srv.led_on = true;
      break;
    case LED_MODE_OFF:
      led_srv.led_on = false;
      break;
    case LED_MODE_BLINK_FAST:
    case LED_MODE_BLINK_MED:
    case LED_MODE_BLINK_LOW:
      led_srv.led_on = !led_srv.led_on;
      break;
    default:
      led_srv.led_on = false;
      break;
  }
  k_work_submit(&led_srv.work);
}

static void led_timeout_timer_handler(struct k_timer* timer) {
  LOG_INF("LED duration expired, turning off");
  led_srv.mode = LED_MODE_OFF;
  led_srv.led_on = false;
  k_timer_stop(&led_srv.timer);
  k_work_submit(&led_srv.work);
}

int led_init(void) {
  led_srv.strip = DEVICE_DT_GET(STRIP_NODE);
  if (!device_is_ready(led_srv.strip)) {
    LOG_ERR("LED strip device %s is not ready", led_srv.strip->name);
    return -ENODEV;
  }
  led_srv.mode = LED_MODE_OFF;
  led_srv.color = LED_COLOR_OFF;
  led_srv.pulse_ms = LED_PULSE_DEFAULT_MS;
  led_srv.duration_ms = K_NO_WAIT;
  led_srv.led_on = false;
  k_work_init(&led_srv.work, led_work_handler);
  k_timer_init(&led_srv.timer, led_timer_handler, NULL);
  k_timer_init(&led_srv.timeout_timer, led_timeout_timer_handler, NULL);
  LOG_INF("LED service initialized");

  set_led_mode(LED_MODE_ON, LED_COLOR_RED, K_MSEC(200));
  return 0;
}

int set_led_mode(led_mode_t mode, struct led_rgb color, k_timeout_t duration_ms) {
  led_srv.mode = mode;
  led_srv.color = color;
  led_srv.duration_ms = duration_ms;
  led_srv.led_on = (mode == LED_MODE_ON);

  uint32_t pulse = led_srv.pulse_ms;
  switch (mode) {
    case LED_MODE_BLINK_FAST:
      pulse = 50;
      break;
    case LED_MODE_BLINK_MED:
      pulse = 200;
      break;
    case LED_MODE_BLINK_LOW:
      pulse = 500;
      break;
    case LED_MODE_ON:
    case LED_MODE_OFF:
    default:
      pulse = 0;
      break;
  }
  led_srv.pulse_ms = pulse;

  if (pulse > 0) {
    k_timer_start(&led_srv.timer, K_MSEC(pulse), K_MSEC(pulse));
  } else {
    k_timer_stop(&led_srv.timer);
    k_work_submit(&led_srv.work);
  }

  k_timer_start(&led_srv.timeout_timer, duration_ms, K_NO_WAIT);
  return 0;
}

// Optionally, add API to set pulse duration
void led_set_pulse(uint32_t pulse_ms) { led_srv.pulse_ms = pulse_ms; }
