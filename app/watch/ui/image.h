#pragma once

#include <memory>

#include "watch/ui/component.h"

class Image : public Component {
public:
  Image(Component *parent, const char *glyph);

  static std::unique_ptr<Image> Create(Component *parent, const char *glyph);
};
