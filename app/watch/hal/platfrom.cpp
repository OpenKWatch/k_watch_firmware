#include "watch/hal/platfrom.h"

#include <zephyr/kernel.h>

#include <ctime>
#include <utility>

#include "watch/hal/logger.h"

extern "C" {
#include "event.h"
#include "hal/ancs_client.h"
#include "hal/ble.h"
#include "hal/led.h"
#include "hal/power.h"
#include "hal/rtc.h"
}

namespace {
const auto logger = Log::make("Platfrom");
constexpr size_t kPlatformEventQueueSize = 16;
constexpr size_t kMaxNotifications = 20;

K_MSGQ_DEFINE(platform_msgq, sizeof(app_event_t), kPlatformEventQueueSize, 4);

void free_event_payload_if_needed(const app_event_t& event) {
  if (event.ptr == nullptr) {
    return;
  }

  if (event.type == APP_EVENT_BLE_ANCS) {
    ancs_noti_info_t* info = static_cast<ancs_noti_info_t*>(event.ptr);
    ancs_noti_info_free(info);
    k_free(info);
    return;
  }

  if (event.type == APP_EVENT_BLE_CTS) {
    k_free(event.ptr);
  }
}

bool rtc_time_to_cached_tm(struct tm* out_time) {
  struct rtc_time rtc_now = {0};
  if (rtc_time_get(&rtc_now) < 0) {
    return false;
  }

  *out_time = *rtc_time_to_tm(&rtc_now);
  return true;
}
}  // namespace

Platfrom& Platfrom::Instance() {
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

  if (!rtc_time_to_cached_tm(&cached_time_)) {
    logger.warn("Failed to initialize cached time from RTC");
  }

  logger.info("HAL initialized");
  return 0;
}

void Platfrom::process_events() {
  app_event_t lower_event = {};
  while (event_get(&lower_event, K_NO_WAIT) == 0) {
    if (k_msgq_put(&platform_msgq, &lower_event, K_NO_WAIT) != 0) {
      logger.warn("platform_msgq full, dropping event type: %u", lower_event.type);
      free_event_payload_if_needed(lower_event);
    }
  }

  app_event_t event = {};
  while (k_msgq_get(&platform_msgq, &event, K_NO_WAIT) == 0) {
    switch (event.type) {
      case APP_EVENT_RTC_ALARM:
        if (!increment_cached_time_by_minute()) {
          logger.warn("Failed to increment cached time from RTC alarm");
        }
        break;

      case APP_EVENT_BLE_ANCS: {
        ancs_noti_info_t* info = static_cast<ancs_noti_info_t*>(event.ptr);
        if (info != nullptr) {
          Notification noti = {
              .app = info->app ? info->app : "",
              .title = info->title ? info->title : "",
              .message = info->message ? info->message : "",
          };
          notifications_.push_back(std::move(noti));
          if (notifications_.size() > kMaxNotifications) {
            notifications_.erase(notifications_.begin());
          }
        }
        break;
      }

      case APP_EVENT_BLE_CTS: {
        struct rtc_time* new_time = static_cast<struct rtc_time*>(event.ptr);
        if (new_time != nullptr) {
          int ret = rtc_time_set(new_time);
          if (ret < 0) {
            logger.error("Failed to write CTS time to RTC: %d", ret);
          } else {
            cached_time_ = *rtc_time_to_tm(new_time);
          }
        }
        break;
      }

      case APP_EVENT_BATTERY:
        battery_percent_ = static_cast<uint8_t>(event.value & 0xFFu);
        is_charging_ = ((event.value >> 8) & 0x1u) != 0u;
        break;

      default:
        logger.warn("Unhandled event type: %u", event.type);
        break;
    }

    free_event_payload_if_needed(event);
  }
}

bool Platfrom::get_current_time(struct tm* out_time) const {
  if (out_time == nullptr) {
    return false;
  }

  *out_time = cached_time_;
  return true;
}

const std::vector<Platfrom::Notification>& Platfrom::get_notifications() const { return notifications_; }

bool Platfrom::increment_cached_time_by_minute() {
  struct tm normalized = cached_time_;
  normalized.tm_isdst = -1;
  time_t base = mktime(&normalized);
  if (base == static_cast<time_t>(-1)) {
    if (!rtc_time_to_cached_tm(&cached_time_)) {
      logger.warn("Failed to read RTC after cached-time normalize error");
      return false;
    }
    normalized = cached_time_;
    normalized.tm_isdst = -1;
    base = mktime(&normalized);
    if (base == static_cast<time_t>(-1)) {
      return false;
    }
  }

  const time_t minute_later = base + 60;
  struct tm* updated = localtime(&minute_later);
  if (updated == nullptr) {
    return false;
  }

  cached_time_ = *updated;
  return true;
}
