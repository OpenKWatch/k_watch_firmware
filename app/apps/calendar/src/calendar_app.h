#pragma once

#include "watch/app/application.h"

class CalendarApp : public Application {
public:
  void OnCreate() override;
  const lv_image_dsc_t *get_icon() override;
  std::string get_label() override;
  uint32_t get_flags() override;
};
