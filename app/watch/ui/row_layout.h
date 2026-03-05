#pragma once

#include <memory>

#include "watch/ui/component.h"

class RowLayout : public Component {
public:
  explicit RowLayout(Component *parent);

  static std::unique_ptr<RowLayout> Create(Component *parent);
};
