# SPDX-License-Identifier: Apache-2.0

cmake_minimum_required(VERSION 3.20.0)

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(hello_world)

target_include_directories(app PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}/../../modules/lib/gui
  ${CMAKE_CURRENT_SOURCE_DIR}/../../modules/lib/gui/lvgl
  ${CMAKE_CURRENT_SOURCE_DIR}/src
  ${CMAKE_CURRENT_SOURCE_DIR}
  ${ZEPHYR_BASE}/modules/lvgl/include
)
target_compile_definitions(app PRIVATE
  LV_CONF_PATH="${ZEPHYR_BASE}/modules/lvgl/include/lv_conf.h"
)

add_subdirectory(watch)
add_subdirectory(apps)
add_subdirectory(watchfaces)
add_subdirectory(src/ui)

target_sources(app PRIVATE
  src/main.cpp
  src/hal/ble.c
  src/hal/led.c
  src/hal/led_shell.c
  src/hal/buttons.c
  src/hal/rtc.c
  src/hal/cts_client.c
  src/hal/ancs_client.c
  src/hal/power.c
  src/app.c
  src/app/modes.c
  src/app/model.c
  src/event.c
  src/app/screens/watchface_screen.c
  src/app/screens/noti_screen.c
  src/driver/LPM013M126A.c
)
