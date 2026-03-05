#pragma once

#include "watch/app/activity.h"

class HelloActivity : public Activity {
public:
  static constexpr uint32_t kActivityId = 1;

  HelloActivity();

protected:
  void OnCreateUI(lv_obj_t *root) override;
};
