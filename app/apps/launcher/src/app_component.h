#pragma once

#include <memory>

#include "watch/ui/list_item.h"

class AppComponent : public ListItem {
 public:
  AppComponent(Component *parent, const void *icon_src, const char *app_label);

  static std::unique_ptr<AppComponent> Create(Component *parent, const void *icon_src, const char *app_label);
};
