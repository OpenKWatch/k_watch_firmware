#include "watch/hal/platfrom.h"

#include "watch/hal/logger.h"

extern "C" {
#include "hal/ancs_client.h"
#include "hal/ble.h"
#include "hal/led.h"
#include "hal/power.h"
#include "hal/rtc.h"
}

namespace {
const auto logger = Log::make("Platfrom");
}

Platfrom &Platfrom::Instance() {
  static Platfrom instance;
  return instance;
}

int Platfrom::init_hal() {
  int ret = rtc_init();
  if (ret < 0) {
    logger.error("rtc_init failed: %d", ret);
    return ret;
  }

  ret = led_init();
  if (ret < 0) {
    logger.error("led_init failed: %d", ret);
    return ret;
  }

  ret = power_init();
  if (ret < 0) {
    logger.error("power_init failed: %d", ret);
    return ret;
  }

  ret = ble_init();
  if (ret < 0) {
    logger.error("ble_init failed: %d", ret);
    return ret;
  }

  ret = rtc_minute_alarm_enable();
  if (ret < 0) {
    logger.error("rtc_minute_alarm_enable failed: %d", ret);
    return ret;
  }

  logger.info("HAL initialized");
  return 0;
}

bool Platfrom::get_time(struct tm *out_time) const {
  if (out_time == nullptr) {
    return false;
  }

  struct rtc_time rtc_now = {0};
  if (rtc_time_get(&rtc_now) < 0) {
    return false;
  }

  *out_time = *rtc_time_to_tm(&rtc_now);
  return true;
}

bool Platfrom::get_notifications(Notification *out_notification) const {
  if (out_notification == nullptr) {
    return false;
  }

  ancs_noti_info_t *info = ancs_noti_latest_clone();
  if (info == nullptr) {
    return false;
  }

  out_notification->app = info->app ? info->app : "";
  out_notification->title = info->title ? info->title : "";
  out_notification->message = info->message ? info->message : "";
  ancs_noti_info_free(info);
  return true;
}
