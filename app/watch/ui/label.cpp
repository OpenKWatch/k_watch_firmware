#include "watch/ui/label.h"

Label::Label(Component *parent, const char *text) : Component(lv_label_create(parent->object())) {
  lv_label_set_text(object_, text);
}

std::unique_ptr<Label> Label::Create(Component *parent, const char *text) {
  return std::make_unique<Label>(parent, text);
}
