#include "watch/ui/component.h"

Component::Component(lv_obj_t *object) : object_(object) {}

lv_obj_t *Component::object() const { return object_; }

void Component::SetHighlighted(bool enabled) { LV_UNUSED(enabled); }
