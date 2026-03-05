#pragma once

#include <functional>
#include <memory>
#include <string>
#include <vector>

#include "watch/app/activity.h"
#include "watch/ui/screen.h"

class LauncherActivity : public Activity {
 public:
  static constexpr uint32_t kActivityId = 3;

  LauncherActivity();

 protected:
  void OnCreateUI(lv_obj_t *root) override;

 private:
  struct AppItem {
    const void *icon;
    std::string name;
    std::function<void()> launch;
  };

  std::vector<AppItem> apps_;
  std::unique_ptr<ListScreen> list_screen_;

  void OpenSelectedApp(size_t index);
};
