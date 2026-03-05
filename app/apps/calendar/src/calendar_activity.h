#pragma once

#include "watch/app/activity.h"

class CalendarActivity : public Activity {
public:
  static constexpr uint32_t kActivityId = 5;

  CalendarActivity();

protected:
  void OnCreateUI(lv_obj_t *root) override;
};
