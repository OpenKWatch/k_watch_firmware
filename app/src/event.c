#include "event.h"

#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(event_module, LOG_LEVEL_DBG);

K_MSGQ_DEFINE(app_msgq, sizeof(app_event_t), 10, 4);
static struct k_poll_signal lvgl_activity_signal;
static bool lvgl_activity_signal_initialized;

static void ensure_lvgl_activity_signal_initialized(void) {
  if (!lvgl_activity_signal_initialized) {
    k_poll_signal_init(&lvgl_activity_signal);
    lvgl_activity_signal_initialized = true;
  }
}

int event_post(app_event_t* event) {
  LOG_INF("Posting event type: %u", event->type);
  return k_msgq_put(&app_msgq, event, K_NO_WAIT);
}

void event_signal_lvgl_activity(void) {
  ensure_lvgl_activity_signal_initialized();
  (void)k_poll_signal_raise(&lvgl_activity_signal, 1);
}

int event_get(app_event_t* event, k_timeout_t timeout) {
  ensure_lvgl_activity_signal_initialized();

  if (K_TIMEOUT_EQ(timeout, K_NO_WAIT)) {
    return k_msgq_get(&app_msgq, event, K_NO_WAIT);
  }

  struct k_poll_event events[] = {
      K_POLL_EVENT_INITIALIZER(K_POLL_TYPE_MSGQ_DATA_AVAILABLE, K_POLL_MODE_NOTIFY_ONLY, &app_msgq),
      K_POLL_EVENT_INITIALIZER(K_POLL_TYPE_SIGNAL, K_POLL_MODE_NOTIFY_ONLY, &lvgl_activity_signal),
  };

  int ret = k_poll(events, ARRAY_SIZE(events), timeout);
  if (ret != 0) {
    return ret;
  }

  if (events[1].state == K_POLL_STATE_SIGNALED) {
    k_poll_signal_reset(&lvgl_activity_signal);
  }

  return k_msgq_get(&app_msgq, event, K_NO_WAIT);
}
