#include "watch/app/application.h"

#include <utility>

#include "watch/system/activity_manager.h"
#include "watch/system/system.h"

namespace {
std::vector<Application::Factory> &app_factories() {
  static std::vector<Application::Factory> factories;
  return factories;
}
} // namespace

bool Application::Register(Factory factory) {
  app_factories().push_back(std::move(factory));
  return true;
}

const std::vector<Application::Factory> &Application::RegisteredApps() { return app_factories(); }

void Application::Start(ActivityPtr activity) {
  if (!activity) {
    return;
  }
  System::Instance().activity_manager()->PushActivity(std::move(activity));
}
