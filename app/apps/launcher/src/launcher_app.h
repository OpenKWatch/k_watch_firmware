#pragma once

#include "watch/app/application.h"

class LauncherApp : public Application {
public:
  void OnCreate() override;
  uint32_t get_flags() override;
};
