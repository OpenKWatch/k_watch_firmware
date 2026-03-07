#include "system.h"

#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/display.h>

#include "activity_manager.h"
#include "lvgl.h"
#include "watch/app/application.h"
#include "watch/hal/logger.h"

static const auto logger = Log::make("System");

namespace {
constexpr uint32_t kAmbientTimeoutMs = 10000U;
constexpr uint8_t kActiveBrightnessPercent = 20U;
constexpr uint8_t kAmbientBrightnessPercent = 0U;

const struct device* const kDisplayDev = DEVICE_DT_GET(DT_CHOSEN(zephyr_display));

void SetBacklight(uint8_t brightness_percent) {
  if (!device_is_ready(kDisplayDev)) {
    logger.warn("Display device not ready for brightness update");
    return;
  }

  const int ret = display_set_brightness(kDisplayDev, brightness_percent);
  if (ret != 0) {
    logger.warn("display_set_brightness(%u) failed: %d", brightness_percent, ret);
  }
}
}  // namespace

void SystemApp_Bootstrap();

System* System::instance_ = nullptr;

System::System() : activity_manager_(std::make_unique<ActivityManager>()) {
  instance_ = this;
  installed_apps_ = Application::RegisteredApps();
  logger.info("Installed app count: %zu", installed_apps_.size());
  logger.info("System initialized");
  SystemApp_Bootstrap();
  SetBacklight(kActiveBrightnessPercent);
}

System& System::Instance() {
  if (!instance_) {
    instance_ = new System();
  }
  return *instance_;
}

ActivityManager* System::activity_manager() const { return activity_manager_.get(); }

const std::vector<Application::Factory>& System::installed_apps() const { return installed_apps_; }

std::unique_ptr<Application> System::CreateAppByFlag(uint32_t flag) const {
  for (const auto& factory : installed_apps_) {
    if (!factory) {
      continue;
    }

    auto app = factory();
    if (!app) {
      continue;
    }

    if ((app->get_flags() & flag) != 0u) {
      return app;
    }
  }

  return nullptr;
}

void System::UpdateAmbientMode() {
  lv_display_t* display = lv_display_get_default();
  if (display == nullptr) {
    return;
  }

  const uint32_t inactive_time_ms = lv_display_get_inactive_time(display);
  if (!is_ambient_mode_ && inactive_time_ms >= kAmbientTimeoutMs) {
    EnterAmbientMode();
    return;
  }

  if (is_ambient_mode_ && inactive_time_ms < kAmbientTimeoutMs) {
    ExitAmbientMode();
  }
}

void System::EnterAmbientMode() {
  ReturnToWatchface();
  SetBacklight(kAmbientBrightnessPercent);
  is_ambient_mode_ = true;
  logger.info("Entered ambient mode");
}

void System::ExitAmbientMode() {
  SetBacklight(kActiveBrightnessPercent);
  is_ambient_mode_ = false;
  logger.info("Exited ambient mode");
}

void System::ReturnToWatchface() {
  if (activity_manager_ == nullptr) {
    return;
  }

  while (activity_manager_->StackSize() > 1U) {
    activity_manager_->PopActivity();
  }

  if (activity_manager_->IsEmpty()) {
    auto watchface_app = CreateAppByFlag(Application::kFlagWatchfaceManager);
    if (!watchface_app) {
      logger.error("Watchface manager app not found during ambient transition");
      return;
    }
    watchface_app->OnCreate();
  }
}
