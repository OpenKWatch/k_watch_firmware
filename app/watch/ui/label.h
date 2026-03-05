#pragma once

#include <memory>

#include "watch/ui/component.h"

class Label : public Component {
public:
  Label(Component *parent, const char *text);

  static std::unique_ptr<Label> Create(Component *parent, const char *text);
};
