#pragma once

#include "watch/app/activity.h"

class HealthActivity : public Activity {
public:
  static constexpr uint32_t kActivityId = 6;

  HealthActivity();

protected:
  void OnCreateUI(lv_obj_t *root) override;
};
