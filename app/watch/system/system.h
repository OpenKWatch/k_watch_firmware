#pragma once

#include <memory>
#include <type_traits>
#include <utility>
#include <vector>

#include "watch/app/application.h"
#include "watch/system/activity_manager.h"

// Global system state
class System {
public:
  System();
  ~System() = default;

  static System &Instance();

  ActivityManager *activity_manager() const;

  template <typename TActivity, typename... TArgs>
  void PushActivity(TArgs &&...args) {
    static_assert(std::is_base_of<IActivity, TActivity>::value,
                  "TActivity must derive from IActivity");
    activity_manager_->PushActivity(
        std::make_unique<TActivity>(std::forward<TArgs>(args)...));
  }

  const std::vector<Application::Factory> &installed_apps() const;
  std::unique_ptr<Application> CreateAppByFlag(uint32_t flag) const;
  void UpdateAmbientMode();

private:
  void EnterAmbientMode();
  void ExitAmbientMode();
  void ReturnToWatchface();

  static System *instance_;
  std::unique_ptr<ActivityManager> activity_manager_;
  std::vector<Application::Factory> installed_apps_;
  bool is_ambient_mode_ = false;
};

// C interface for HAL
#ifdef __cplusplus
extern "C" {
#endif

void ui_init();

#ifdef __cplusplus
}
#endif
