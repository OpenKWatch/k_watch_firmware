/*
 * Copyright 2026
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#ifndef KWATCH_LVGL_COMMON_INPUT_H_
#define KWATCH_LVGL_COMMON_INPUT_H_

#include <lvgl.h>
#include <zephyr/device.h>
#include <zephyr/input/input.h>
#include <zephyr/kernel.h>

#ifdef __cplusplus
extern "C" {
#endif

struct kwatch_lvgl_common_input_config {
  struct k_msgq* event_msgq;
  const struct device* display_dev;
};

struct kwatch_lvgl_common_input_data {
  lv_indev_t* indev;
  lv_indev_data_t pending_event;
  lv_indev_data_t previous_event;
  struct k_work read_work;
};

lv_indev_t* kwatch_lvgl_input_get_indev(const struct device* dev);
int kwatch_lvgl_input_register_driver(lv_indev_type_t indev_type, const struct device* dev);
int kwatch_lvgl_init_input_devices(void);
void kwatch_lvgl_input_schedule_read(const struct device* dev);
void kwatch_lvgl_input_wake_main_loop(void);

#define KWATCH_LVGL_INPUT_EVENT_MSGQ(inst, type) kwatch_lvgl_input_msgq_##type##_##inst
#define KWATCH_LVGL_INPUT_DEVICE(inst) DEVICE_DT_GET_OR_NULL(DT_INST_PHANDLE(inst, input))

#define KWATCH_LVGL_INPUT_DEFINE(inst, type, msgq_size, process_evt_cb)                                        \
  INPUT_CALLBACK_DEFINE_NAMED(KWATCH_LVGL_INPUT_DEVICE(inst), process_evt_cb, (void*)DEVICE_DT_INST_GET(inst), \
                              process_evt_cb_##inst);                                                          \
  K_MSGQ_DEFINE(kwatch_lvgl_input_msgq_##type##_##inst, sizeof(lv_indev_data_t), msgq_size, 4)

#ifdef __cplusplus
}
#endif

#endif /* KWATCH_LVGL_COMMON_INPUT_H_ */
