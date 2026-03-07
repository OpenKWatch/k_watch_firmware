#include "event.h"

void kwatch_lvgl_input_wake_main_loop(void) { event_signal_lvgl_activity(); }
