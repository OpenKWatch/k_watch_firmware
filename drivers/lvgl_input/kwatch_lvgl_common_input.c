/*
 * Copyright 2026
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include "kwatch_lvgl_common_input.h"

#include <errno.h>
#include <lvgl_display.h>
#include <lvgl_input_device.h>
#include <lvgl_zephyr.h>
#include <string.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include <zephyr/toolchain/common.h>

#include "kwatch_lvgl_keypad_input.h"

LOG_MODULE_DECLARE(lvgl, CONFIG_LV_Z_LOG_LEVEL);

__weak void kwatch_lvgl_input_wake_main_loop(void) {}

lv_indev_t* kwatch_lvgl_input_get_indev(const struct device* dev) {
  struct kwatch_lvgl_common_input_data* common_data = dev->data;

  return common_data->indev;
}

static void kwatch_lvgl_input_read_cb(lv_indev_t* indev, lv_indev_data_t* data) {
  const struct device* dev = lv_indev_get_user_data(indev);
  const struct kwatch_lvgl_common_input_config* cfg = dev->config;
  struct kwatch_lvgl_common_input_data* common_data = dev->data;

  if (k_msgq_get(cfg->event_msgq, data, K_NO_WAIT) != 0) {
    memcpy(data, &common_data->previous_event, sizeof(lv_indev_data_t));
    data->continue_reading = false;
    return;
  }

  memcpy(&common_data->previous_event, data, sizeof(lv_indev_data_t));
  data->continue_reading = k_msgq_num_used_get(cfg->event_msgq) > 0;
}

static lv_display_t* kwatch_lvgl_input_get_display(const struct device* dev) {
  const struct kwatch_lvgl_common_input_config* cfg = dev->config;
  const struct device* disp_dev = cfg->display_dev;
  struct lvgl_disp_data* lv_disp_data;
  lv_display_t* lv_disp = NULL;

  if (disp_dev == NULL) {
    LOG_DBG("No display phandle in DT, defaulting to LV default display");
    return lv_display_get_default();
  }

  for (int i = 0; i < DT_ZEPHYR_DISPLAYS_COUNT; i++) {
    lv_disp = lv_display_get_next(lv_disp);
    if (lv_disp == NULL) {
      LOG_ERR("Could not find LV display objects of all Zephyr displays");
      break;
    }

    lv_disp_data = (struct lvgl_disp_data*)lv_display_get_user_data(lv_disp);
    if (disp_dev == lv_disp_data->display_dev) {
      return lv_disp;
    }
  }

  LOG_ERR("LV display for display device %s not found", disp_dev->name);
  __ASSERT_NO_MSG(false);

  return NULL;
}

static void kwatch_lvgl_input_read_work_handler(struct k_work* work) {
  struct kwatch_lvgl_common_input_data* common_data =
      CONTAINER_OF(work, struct kwatch_lvgl_common_input_data, read_work);

  if (common_data->indev == NULL) {
    return;
  }

  lvgl_lock();
  lv_indev_read(common_data->indev);
  lvgl_unlock();
}

void kwatch_lvgl_input_schedule_read(const struct device* dev) {
  struct kwatch_lvgl_common_input_data* common_data = dev->data;
  int ret;

  if (common_data->indev == NULL) {
    return;
  }

  ret = k_work_submit(&common_data->read_work);
  if ((ret < 0) && (ret != -EALREADY)) {
    LOG_WRN("Failed to submit keypad read work (%d)", ret);
  }
}

int kwatch_lvgl_input_register_driver(lv_indev_type_t indev_type, const struct device* dev) {
  struct kwatch_lvgl_common_input_data* common_data = dev->data;
  lv_display_t* disp;

  if (common_data == NULL) {
    return -EINVAL;
  }

  k_work_init(&common_data->read_work, kwatch_lvgl_input_read_work_handler);

  common_data->indev = lv_indev_create();
  if (common_data->indev == NULL) {
    return -EINVAL;
  }

  lv_indev_set_type(common_data->indev, indev_type);
  lv_indev_set_read_cb(common_data->indev, kwatch_lvgl_input_read_cb);
  lv_indev_set_user_data(common_data->indev, (void*)dev);
  lv_indev_set_mode(common_data->indev, LV_INDEV_MODE_EVENT);

  disp = kwatch_lvgl_input_get_display(dev);
  lv_indev_set_display(common_data->indev, disp);

  return 0;
}

#define KWATCH_LV_DEV_INIT(node_id, init_fn)   \
  do {                                         \
    int ret = init_fn(DEVICE_DT_GET(node_id)); \
    if (ret) {                                 \
      return ret;                              \
    }                                          \
  } while (0)

int kwatch_lvgl_init_input_devices(void) {
#ifdef CONFIG_KWATCH_LVGL_KEYPAD_INPUT
  DT_FOREACH_STATUS_OKAY_VARGS(kwatch_lvgl_keypad_input, KWATCH_LV_DEV_INIT, kwatch_lvgl_keypad_input_init);
#endif

  return 0;
}

static int kwatch_lvgl_input_sys_init(void) { return kwatch_lvgl_init_input_devices(); }

SYS_INIT(kwatch_lvgl_input_sys_init, APPLICATION, CONFIG_KWATCH_LVGL_INPUT_INIT_PRIORITY);
