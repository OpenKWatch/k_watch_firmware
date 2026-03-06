#pragma once

#include <memory>

#include "watch/ui/list_item.h"

class NotiComponent : public ListItem {
 public:
  NotiComponent(Component *parent, const char *app_label, const char *preview_text);

  static std::unique_ptr<NotiComponent> Create(Component *parent, const char *app_label, const char *preview_text);
};
