#include "system.h"

#include "activity_manager.h"
#include "watch/app/application.h"
#include "watch/hal/logger.h"

static const auto logger = Log::make("System");

void SystemApp_Bootstrap();

System *System::instance_ = nullptr;

System::System() : activity_manager_(std::make_unique<ActivityManager>()) {
  instance_ = this;
  installed_apps_ = Application::RegisteredApps();
  logger.info("Installed app count: %zu", installed_apps_.size());
  logger.info("System initialized");
  SystemApp_Bootstrap();
}

System &System::Instance() {
  if (!instance_) {
    instance_ = new System();
  }
  return *instance_;
}

ActivityManager *System::activity_manager() const { return activity_manager_.get(); }

const std::vector<Application::Factory> &System::installed_apps() const { return installed_apps_; }

std::unique_ptr<Application> System::CreateAppByFlag(uint32_t flag) const {
  for (const auto &factory : installed_apps_) {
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
