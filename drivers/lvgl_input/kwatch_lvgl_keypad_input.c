/*
 * Copyright 2026
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#define DT_DRV_COMPAT kwatch_lvgl_keypad_input

#include "kwatch_lvgl_keypad_input.h"

#include <stdint.h>
#include <zephyr/logging/log.h>
#include <zephyr/sys/util.h>

#include "kwatch_lvgl_common_input.h"

LOG_MODULE_DECLARE(lvgl, CONFIG_LV_Z_LOG_LEVEL);

struct kwatch_lvgl_keypad_input_config {
  struct kwatch_lvgl_common_input_config common_config; /* Must be first member */
  const uint16_t* input_codes;
  const uint16_t* lvgl_codes;
  uint8_t num_codes;
};

static void kwatch_lvgl_keypad_process_event(struct input_event* evt, void* user_data) {
  const struct device* dev = user_data;
  struct kwatch_lvgl_common_input_data* data = dev->data;
  const struct kwatch_lvgl_keypad_input_config* cfg = dev->config;
  uint8_t i;

  for (i = 0; i < cfg->num_codes; i++) {
    if (evt->code == cfg->input_codes[i]) {
      data->pending_event.key = cfg->lvgl_codes[i];
      break;
    }
  }

  if (i == cfg->num_codes) {
    LOG_WRN("Ignored input event: %u", evt->code);
    return;
  }

  data->pending_event.state = evt->value ? LV_INDEV_STATE_PRESSED : LV_INDEV_STATE_RELEASED;
  if (k_msgq_put(cfg->common_config.event_msgq, &data->pending_event, K_NO_WAIT) != 0) {
    LOG_WRN("Could not put input data into keypad queue");
    return;
  }

  kwatch_lvgl_input_wake_main_loop();
  kwatch_lvgl_input_schedule_read(dev);
}

int kwatch_lvgl_keypad_input_init(const struct device* dev) {
  return kwatch_lvgl_input_register_driver(LV_INDEV_TYPE_KEYPAD, dev);
}

#define ASSERT_PROPERTIES(inst)                                                           \
  BUILD_ASSERT(DT_INST_PROP_LEN(inst, input_codes) == DT_INST_PROP_LEN(inst, lvgl_codes), \
               "Property input-codes must have same length as lvgl-codes.")

#define KWATCH_LVGL_KEYPAD_INPUT_DEFINE(inst)                                                      \
  ASSERT_PROPERTIES(inst);                                                                         \
  KWATCH_LVGL_INPUT_DEFINE(inst, keypad, CONFIG_KWATCH_LVGL_KEYPAD_INPUT_MSGQ_COUNT,               \
                           kwatch_lvgl_keypad_process_event);                                      \
  static const uint16_t kwatch_lvgl_keypad_input_codes_##inst[] = DT_INST_PROP(inst, input_codes); \
  static const uint16_t kwatch_lvgl_keypad_lvgl_codes_##inst[] = DT_INST_PROP(inst, lvgl_codes);   \
  static const struct kwatch_lvgl_keypad_input_config kwatch_lvgl_keypad_input_config_##inst = {   \
      .common_config.event_msgq = &KWATCH_LVGL_INPUT_EVENT_MSGQ(inst, keypad),                     \
      .common_config.display_dev = DEVICE_DT_GET_OR_NULL(DT_INST_PHANDLE(inst, display)),          \
      .input_codes = kwatch_lvgl_keypad_input_codes_##inst,                                        \
      .lvgl_codes = kwatch_lvgl_keypad_lvgl_codes_##inst,                                          \
      .num_codes = DT_INST_PROP_LEN(inst, input_codes),                                            \
  };                                                                                               \
  static struct kwatch_lvgl_common_input_data kwatch_lvgl_common_input_data_##inst;                \
  DEVICE_DT_INST_DEFINE(inst, NULL, NULL, &kwatch_lvgl_common_input_data_##inst,                   \
                        &kwatch_lvgl_keypad_input_config_##inst, POST_KERNEL, CONFIG_INPUT_INIT_PRIORITY, NULL)

DT_INST_FOREACH_STATUS_OKAY(KWATCH_LVGL_KEYPAD_INPUT_DEFINE)
