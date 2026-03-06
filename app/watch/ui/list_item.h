#pragma once

#include "watch/ui/component.h"

class ListItem : public Component {
 public:
  explicit ListItem(lv_obj_t *object);

  void SetHighlighted(bool enabled) override;
};