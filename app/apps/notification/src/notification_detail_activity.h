#pragma once

#include <string>

#include "watch/app/activity.h"

class NotificationDetailActivity : public Activity {
public:
  static constexpr uint32_t kActivityId = 5;

  NotificationDetailActivity(std::string title, std::string content);

protected:
  void OnCreateUI(lv_obj_t *root) override;

private:
  std::string title_;
  std::string content_;
};
