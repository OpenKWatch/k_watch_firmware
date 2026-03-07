/*
 * Copyright 2026
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#ifndef KWATCH_LVGL_KEYPAD_INPUT_H_
#define KWATCH_LVGL_KEYPAD_INPUT_H_

#include <zephyr/device.h>

#ifdef __cplusplus
extern "C" {
#endif

int kwatch_lvgl_keypad_input_init(const struct device* dev);

#ifdef __cplusplus
}
#endif

#endif /* KWATCH_LVGL_KEYPAD_INPUT_H_ */
