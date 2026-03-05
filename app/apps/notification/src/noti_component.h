#pragma once

#include <memory>

#include "watch/ui/component.h"

class NotiComponent : public Component {
 public:
  NotiComponent(Component *parent, const char *app_label, const char *preview_text);
  void set_hightlight(bool enabled);
  void SetHighlighted(bool enabled) override;

  static std::unique_ptr<NotiComponent> Create(Component *parent, const char *app_label, const char *preview_text);
};
