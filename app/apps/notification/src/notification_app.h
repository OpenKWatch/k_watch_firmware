#pragma once

#include "watch/app/application.h"

class NotificationApp : public Application {
public:
  void OnCreate() override;
  const lv_image_dsc_t *get_icon() override;
  uint32_t get_flags() override;
  std::string get_label() override { return "Notification"; }
};
