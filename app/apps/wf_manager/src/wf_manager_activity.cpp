#include "wf_manager_activity.h"

#include "src/core/lv_obj_style_gen.h"
#include "src/misc/lv_color.h"
#include "watch/app/application.h"
#include "watch/hal/logger.h"
#include "watch/system/system.h"

namespace {
const auto logger = Log::make("WatchfaceManagerActivity");
}

WatchfaceManagerActivity::WatchfaceManagerActivity() : Activity(kActivityId) {
  watchface_factories_ = IWatchface::RegisteredWatchfaces();
}

WatchfaceManagerActivity::~WatchfaceManagerActivity() {
  StopUpdateTimer();
  if (current_watchface_) {
    current_watchface_->Unload();
  }
}

void WatchfaceManagerActivity::OnCreateUI(lv_obj_t *root) {
  watchface_container_ = root;

  lv_obj_set_scrollbar_mode(root, LV_SCROLLBAR_MODE_OFF);
  lv_obj_add_flag(root, LV_OBJ_FLAG_CLICKABLE);
  lv_obj_add_flag(root, LV_OBJ_FLAG_CLICK_FOCUSABLE);
  lv_obj_add_event_cb(root, OnKeyEvent, LV_EVENT_KEY, this);

  lv_group_t *group = lv_group_get_default();
  if (group) {
    lv_group_add_obj(group, root);
    lv_group_focus_obj(root);
  }

  LoadDefaultWatchface();
  RenderWatchface();
  StartUpdateTimer();
}

void WatchfaceManagerActivity::OnResume() {
  Activity::OnResume();
  StartUpdateTimer();
}

void WatchfaceManagerActivity::OnPause() {
  StopUpdateTimer();
  Activity::OnPause();
}

void WatchfaceManagerActivity::OnKeyEvent(lv_event_t *e) {
  auto *activity = static_cast<WatchfaceManagerActivity *>(lv_event_get_user_data(e));
  if (activity == nullptr) {
    return;
  }

  activity->HandleKey(lv_event_get_key(e));
}

void WatchfaceManagerActivity::OnTick(lv_timer_t *timer) {
  auto *activity = static_cast<WatchfaceManagerActivity *>(lv_timer_get_user_data(timer));
  if (!activity || !activity->current_watchface_) {
    return;
  }

  activity->current_watchface_->Update();
}

void WatchfaceManagerActivity::HandleKey(uint32_t key) {
  switch (key) {
    case LV_KEY_ESC:
      StartNotification();
      break;
    case LV_KEY_ENTER:
      StartLauncher();
      break;
    case LV_KEY_UP:
      NextWatchface();
      break;
    default:
      break;
  }
}

void WatchfaceManagerActivity::StartNotification() {
  logger.info("Start notification");
  auto notification_app = System::Instance().CreateAppByFlag(Application::kFlagNotificationApp);
  if (!notification_app) {
    logger.warn("Notification app not found");
    return;
  }

  notification_app->OnCreate();
}

void WatchfaceManagerActivity::StartLauncher() {
  logger.info("Start launcher");
  auto launcher_app = System::Instance().CreateAppByFlag(Application::kFlagLauncherApp);
  if (!launcher_app) {
    logger.warn("Launcher app not found");
    return;
  }

  launcher_app->OnCreate();
}

void WatchfaceManagerActivity::NextWatchface() {
  if (watchface_factories_.empty()) {
    logger.warn("No watchfaces available");
    return;
  }

  current_watchface_index_ = (current_watchface_index_ + 1) % watchface_factories_.size();
  LoadDefaultWatchface();
  RenderWatchface();

  if (current_watchface_) {
    logger.info("Switched to watchface: %s", current_watchface_->GetName());
  }
}

void WatchfaceManagerActivity::LoadDefaultWatchface() {
  if (watchface_factories_.empty()) {
    current_watchface_.reset();
    return;
  }

  if (current_watchface_) {
    current_watchface_->Unload();
  }

  current_watchface_ = watchface_factories_[current_watchface_index_]();
}

void WatchfaceManagerActivity::RenderWatchface() {
  if (!watchface_container_ || !current_watchface_) {
    return;
  }

  lv_obj_clean(watchface_container_);
  current_watchface_->Render(watchface_container_);
}

void WatchfaceManagerActivity::StartUpdateTimer() {
  if (update_timer_) {
    return;
  }

  update_timer_ = lv_timer_create(OnTick, 1000, this);
}

void WatchfaceManagerActivity::StopUpdateTimer() {
  if (!update_timer_) {
    return;
  }

  lv_timer_delete(update_timer_);
  update_timer_ = nullptr;
}
