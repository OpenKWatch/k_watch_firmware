#include "launcher_activity.h"

#include <memory>

#include "app_component.h"
#include "watch/app/application.h"
#include "watch/hal/logger.h"
#include "watch/system/system.h"

namespace {
const auto logger = Log::make("LauncherActivity");
}

LauncherActivity::LauncherActivity() : Activity(kActivityId) {
  for (const auto &factory : System::Instance().installed_apps()) {
    if (!factory) {
      continue;
    }

    auto app = factory();
    if (!app) {
      continue;
    }

    if ((app->get_flags() & Application::kFlagShowInLauncher) == 0u) {
      continue;
    }

    apps_.push_back({
        app->get_icon(),
        app->get_label(),
        [factory]() {
          auto app_instance = factory();
          if (app_instance) {
            app_instance->OnCreate();
          }
        },
    });
  }
}

void LauncherActivity::OnCreateUI(lv_obj_t *root) {
  list_screen_ = std::make_unique<ListScreen>(
      root, "Launcher",
      [this](Component *parent) {
        std::vector<std::unique_ptr<Component>> items;
        items.reserve(apps_.size());

        for (const auto &app : apps_) {
          auto item = AppComponent::Create(parent, app.icon, app.name.c_str());
          items.emplace_back(std::unique_ptr<Component>(item.release()));
        }

        return items;
      },
      [this](size_t index) { OpenSelectedApp(index); });

  lv_obj_set_scrollbar_mode(root, LV_SCROLLBAR_MODE_OFF);
}

void LauncherActivity::OpenSelectedApp(size_t index) {
  if (index >= apps_.size()) {
    return;
  }

  const auto &selected = apps_[index];
  logger.info("Open app: %s", selected.name.c_str());

  if (!selected.launch) {
    return;
  }

  selected.launch();
}
