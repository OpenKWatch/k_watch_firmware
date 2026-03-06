#include "notification_activity.h"

#include <memory>

#include "noti_component.h"
#include "notification_detail_activity.h"
#include "watch/hal/platfrom.h"
#include "watch/system/system.h"

namespace {
constexpr size_t kPreviewMaxLen = 14;

std::string ShortenContent(const std::string& content) {
  if (content.size() <= kPreviewMaxLen) {
    return content;
  }

  return content.substr(0, kPreviewMaxLen) + "...";
}
}  // namespace

NotificationActivity::NotificationActivity() : Activity(kActivityId) {}

void NotificationActivity::OnCreateUI(lv_obj_t* root) {
  notifications_.clear();
  const auto& platform_notifications = Platfrom::Instance().get_notifications();
  notifications_.reserve(platform_notifications.size());
  for (const auto& item : platform_notifications) {
    notifications_.push_back({item.app, item.message});
  }

  list_screen_ = std::make_unique<ListScreen>(
      root, "Notification",
      [this](Component* parent) {
        std::vector<std::unique_ptr<Component>> items;
        items.reserve(notifications_.size());

        for (const auto& item : notifications_) {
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

  const auto& selected_notification = notifications_[index];
  System::Instance().PushActivity<NotificationDetailActivity>(selected_notification.app, selected_notification.content);
}
