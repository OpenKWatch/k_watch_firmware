#include <lvgl.h>
#include <zephyr/kernel.h>
#include <zephyr/sys/util.h>

#include "app.h"
#include "watch/hal/logger.h"
#include "watch/system/system.h"

int main(void) {
  Log::set_default(Log::Level::kDebug);
  const auto logger = Log::make("APP");
  logger.info("Starting smartwatch runtime (Zephyr)");

#if !IS_ENABLED(CONFIG_LV_Z_AUTO_INIT)
  lv_init();
#endif

  app_init();
  (void)System::Instance();

  while (true) {
    uint32_t sleep_ms = lv_timer_handler();
    if (sleep_ms == LV_NO_TIMER_READY || sleep_ms > 1000U) {
      sleep_ms = 5U;
    }
    k_msleep(sleep_ms);
  }

  return 0;
}
