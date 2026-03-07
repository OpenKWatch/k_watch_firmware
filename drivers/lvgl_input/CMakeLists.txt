# Copyright (c) 2026
# SPDX-License-Identifier: Apache-2.0

zephyr_library()

zephyr_library_sources_ifdef(CONFIG_KWATCH_LVGL_KEYPAD_INPUT
  kwatch_lvgl_common_input.c
  kwatch_lvgl_keypad_input.c
)
