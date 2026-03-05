#include "activity.h"

#include "watch/hal/logger.h"
#include "watch/system/activity_manager.h"
#include "watch/system/system.h"

Activity::Activity(uint32_t activity_id) : activity_id_(activity_id) {}

void Activity::OnCreate() {
  const auto logger = Log::make("Activity");
  logger.debug("Activity %u [OnCreate]", activity_id_);

  if (!root_) {
    root_ = lv_obj_create(lv_screen_active());
    lv_obj_set_size(root_, LV_PCT(100), LV_PCT(100));
    lv_obj_set_pos(root_, 0, 0);
  }

  lv_obj_add_flag(root_, LV_OBJ_FLAG_CLICKABLE);
  lv_obj_add_flag(root_, LV_OBJ_FLAG_CLICK_FOCUSABLE);
  lv_obj_add_event_cb(root_, OnSystemKeyEvent, LV_EVENT_KEY, this);
  logger.debug("Activity %u root=%p key-cb registered", activity_id_, root_);

  lv_group_t *group = lv_group_get_default();
  if (group) {
    lv_group_add_obj(group, root_);
    lv_group_focus_obj(root_);
    logger.debug("Activity %u added to group=%p focused=%p", activity_id_, group, lv_group_get_focused(group));
  } else {
    logger.warn("Activity %u has no default LVGL group", activity_id_);
  }

  OnCreateUI(root_);
}

void Activity::OnSystemKeyEvent(lv_event_t *e) {
  const auto logger = Log::make("Activity");
  auto *activity = static_cast<Activity *>(lv_event_get_user_data(e));
  if (activity == nullptr) {
    logger.warn("OnSystemKeyEvent: user_data is null");
    return;
  }

  const uint32_t key = lv_event_get_key(e);
  logger.debug("OnSystemKeyEvent: activity=%p key=0x%x", activity, key);
  activity->HandleSystemKey(key);
}

void Activity::HandleSystemKey(uint32_t key) {
  const auto logger = Log::make("Activity");
  logger.debug("Activity %u HandleSystemKey key=0x%x", activity_id_, key);

  if (key != LV_KEY_ESC || !ShouldHandleEscAsBack()) {
    logger.debug("Activity %u key ignored (not ESC/back)", activity_id_);
    return;
  }

  logger.info("Activity %u handling ESC as back", activity_id_);
  System::Instance().activity_manager()->PopActivity();
}

void Activity::OnStart() {
  const auto logger = Log::make("Activity");
  logger.debug("Activity %u [OnStart]", activity_id_);
}

void Activity::OnResume() {
  const auto logger = Log::make("Activity");
  logger.debug("Activity %u [OnResume]", activity_id_);

  if (root_) {
    lv_obj_clear_flag(root_, LV_OBJ_FLAG_HIDDEN);

    lv_group_t *group = lv_group_get_default();
    if (group) {
      lv_group_focus_obj(root_);
    }
  }
}

void Activity::OnPause() {
  const auto logger = Log::make("Activity");
  logger.debug("Activity %u [OnPause]", activity_id_);

  if (root_) {
    lv_obj_add_flag(root_, LV_OBJ_FLAG_HIDDEN);
  }
}

void Activity::OnStop() {
  const auto logger = Log::make("Activity");
  logger.debug("Activity %u [OnStop]", activity_id_);
}

void Activity::OnDestroy() {
  const auto logger = Log::make("Activity");
  logger.debug("Activity %u [OnDestroy]", activity_id_);

  if (root_) {
    lv_obj_delete(root_);
    root_ = nullptr;
  }
}
