#include "notification_app.h"

#include "notification_activity.h"

LV_IMAGE_DECLARE(notification_app_icon);

void NotificationApp::OnCreate() { Start(std::make_unique<NotificationActivity>()); }

const lv_image_dsc_t *NotificationApp::get_icon() { return &notification_app_icon; }

uint32_t NotificationApp::get_flags() { return kFlagNotificationApp | kFlagShowInLauncher; }

REGISTER_APP(Notification);
