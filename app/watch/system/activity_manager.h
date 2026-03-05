#pragma once

#include <memory>
#include <vector>

#include "watch/app/i_activity.h"

class ActivityManager {
public:
  using ActivityPtr = std::unique_ptr<IActivity>;

  ActivityManager();
  ~ActivityManager();

  // Push activity onto stack (makes it current)
  void PushActivity(ActivityPtr activity);

  // Pop activity from stack (pops off top activity)
  void PopActivity();

  // Get current (top) activity
  IActivity *CurrentActivity() const;

  // Check if stack is empty
  bool IsEmpty() const { return stack_.empty(); }

  // Get stack size
  size_t StackSize() const { return stack_.size(); }

private:
  void TransitionToPrevious();

  std::vector<ActivityPtr> stack_;
};
