#pragma once

#include <memory>
#include <string>
#include <vector>

#include "watch/app/activity.h"
#include "watch/ui/screen.h"

class Component;

class NotificationActivity : public Activity {
 public:
  static constexpr uint32_t kActivityId = 4;

  struct NotificationItem {
    std::string app;
    std::string content;
  };

  NotificationActivity();

 protected:
  void OnCreateUI(lv_obj_t *root) override;

 private:
  void OpenSelectedNotification(size_t index);

  std::vector<NotificationItem> notifications_;
  std::unique_ptr<ListScreen> list_screen_;
};
