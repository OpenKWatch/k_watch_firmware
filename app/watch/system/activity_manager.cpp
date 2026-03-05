#include "activity_manager.h"

#include "watch/hal/logger.h"

ActivityManager::ActivityManager() {}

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
