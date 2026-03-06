#include <lvgl.h>
#include <zephyr/kernel.h>
#include <zephyr/sys/util.h>

#include "app.h"
#include "watch/hal/logger.h"
#include "watch/hal/platfrom.h"
#include "watch/system/system.h"

int main() {
  Log::set_default(Log::Level::kDebug);
  const auto logger = Log::make("APP");
  logger.info("Starting smartwatch runtime (Zephyr)");

  if (Platfrom::Instance().init_hal() < 0) {
    logger.error("HAL init failed");
  }

  app_init();
  (void)System::Instance();

  while (true) {
    uint32_t sleep_ms = lv_timer_handler();
    // sleep here
    Platfrom::Instance().process_events(sleep_ms);
    System::Instance().UpdateAmbientMode();
  }

  return 0;
}
