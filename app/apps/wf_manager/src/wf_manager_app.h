#pragma once

#include "watch/app/application.h"

class WatchfaceManagerApp : public Application {
public:
  void OnCreate() override;
  uint32_t get_flags() override;
};
