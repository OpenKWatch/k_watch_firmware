#pragma once

#include "lvgl/lvgl.h"

class Component {
 public:
  explicit Component(lv_obj_t *object);
  virtual ~Component() = default;

  lv_obj_t *object() const;
  virtual void SetHighlighted(bool enabled);

 protected:
  lv_obj_t *object_;
};
