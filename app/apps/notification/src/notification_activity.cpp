#include "notification_activity.h"

#include <memory>

#include "noti_component.h"
#include "notification_detail_activity.h"
#include "watch/system/system.h"

namespace {
constexpr size_t kPreviewMaxLen = 14;

std::string ShortenContent(const std::string &content) {
  if (content.size() <= kPreviewMaxLen) {
    return content;
  }

  return content.substr(0, kPreviewMaxLen) + "...";
}
}  // namespace

NotificationActivity::NotificationActivity() : Activity(kActivityId) {
  notifications_ = {
      {"Mail", "Meeting moved to 2:30 PM in room Delta. Please review the updated agenda before joining."},
      {"Calendar", "Doctor appointment tomorrow at 09:15. Leave home by 08:35 to avoid traffic."},
      {"Chat", "Lan: Can you send the latest build screenshot and the crash log from this morning run?"},
      {"Weather", "Heavy rain expected after 6 PM today. Bring an umbrella when leaving office."},
      {"System", "Battery saver enabled automatically at 20%. Some background sync tasks are paused."},
  };
}

void NotificationActivity::OnCreateUI(lv_obj_t *root) {
  list_screen_ = std::make_unique<ListScreen>(
      root, "Notification",
      [this](Component *parent) {
        std::vector<std::unique_ptr<Component>> items;
        items.reserve(notifications_.size());

        for (const auto &item : notifications_) {
          const std::string preview = ShortenContent(item.content);
          auto noti = NotiComponent::Create(parent, item.app.c_str(), preview.c_str());
          items.emplace_back(std::unique_ptr<Component>(noti.release()));
        }

        return items;
      },
      [this](size_t index) { OpenSelectedNotification(index); });

  lv_obj_set_scrollbar_mode(root, LV_SCROLLBAR_MODE_OFF);
}

void NotificationActivity::OpenSelectedNotification(size_t index) {
  if (index >= notifications_.size()) {
    return;
  }

  const auto &selected_notification = notifications_[index];
  System::Instance().PushActivity<NotificationDetailActivity>(selected_notification.app, selected_notification.content);
}
