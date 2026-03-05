#include "activity_manager.h"

#include "watch/hal/logger.h"
#include "lvgl/lvgl.h"

ActivityManager::ActivityManager() {
  const auto logger = Log::make("ActivityManager");

  if (lv_group_get_default() == nullptr) {
    lv_group_set_default(lv_group_create());
    logger.info("Created default LVGL group: %p", lv_group_get_default());
  } else {
    logger.info("Using existing LVGL group: %p", lv_group_get_default());
  }

  lv_group_t *group = lv_group_get_default();
  lv_indev_t *indev = lv_indev_get_next(NULL);
  int bound_keypads = 0;
  while (indev != NULL) {
    if (lv_indev_get_type(indev) == LV_INDEV_TYPE_KEYPAD) {
      lv_indev_set_group(indev, group);
      bound_keypads++;
      logger.debug("Bound keypad indev=%p to group=%p", indev, group);
    }
    indev = lv_indev_get_next(indev);
  }
  logger.info("Bound %d keypad indev(s) to default group", bound_keypads);
}

ActivityManager::~ActivityManager() {
  while (!stack_.empty()) {
    PopActivity();
  }
}

void ActivityManager::PushActivity(ActivityPtr activity) {
  if (!activity) {
    return;
  }

  const auto logger = Log::make("ActivityManager");

  // If there's a current activity, pause/stop it
  if (!stack_.empty()) {
    IActivity *current = stack_.back().get();
    logger.debug("Pausing current activity");
    current->OnPause();
    current->OnStop();
  }

  logger.info("Pushing activity, stack size will be %zu", stack_.size() + 1);

  // Create and resume new activity
  activity->OnCreate();
  activity->OnStart();
  activity->OnResume();

  lv_group_t *group = lv_group_get_default();
  lv_obj_t *focused = group ? lv_group_get_focused(group) : nullptr;
  logger.debug("After resume: group=%p focused=%p", group, focused);

  stack_.push_back(std::move(activity));
}

void ActivityManager::PopActivity() {
  const auto logger = Log::make("ActivityManager");

  if (stack_.empty()) {
    logger.warn("PopActivity called but stack is empty");
    return;
  }

  // Destroy current (top) activity
  IActivity *current = stack_.back().get();
  current->OnPause();
  current->OnStop();
  current->OnDestroy();

  stack_.pop_back();

  logger.info("Popped activity, stack size now %zu", stack_.size());

  // Resume previous activity if any
  if (!stack_.empty()) {
    TransitionToPrevious();
  }
}

IActivity *ActivityManager::CurrentActivity() const {
  if (stack_.empty()) {
    return nullptr;
  }
  return stack_.back().get();
}

void ActivityManager::TransitionToPrevious() {
  if (stack_.empty()) {
    return;
  }

  const auto logger = Log::make("ActivityManager");
  IActivity *prev = stack_.back().get();

  logger.debug("Resuming previous activity");
  prev->OnStart();
  prev->OnResume();
}
