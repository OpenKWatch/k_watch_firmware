#pragma once

#include <memory>

#include "watch/ui/component.h"

class AppComponent : public Component {
 public:
  AppComponent(Component *parent, const void *icon_src, const char *app_label);
  void set_hightlight(bool enabled);
  void SetHighlighted(bool enabled) override;

  static std::unique_ptr<AppComponent> Create(Component *parent, const void *icon_src, const char *app_label);
};
