#ifndef HAL_SIM_H
#define HAL_SIM_H

#include <stdbool.h>
#include <stdint.h>
#include <time.h>

#include "lvgl/lvgl.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef void (*hal_button_event_cb_t)(uint32_t key, bool pressed, void *user_data);

lv_display_t *hal_init(int32_t w, int32_t h);
void hal_set_button_event_callback(hal_button_event_cb_t callback, void *user_data);

time_t hal_time_now();
bool hal_local_time(struct tm *out_time);

#ifdef __cplusplus
}
#endif

#endif // HAL_SIM_H
