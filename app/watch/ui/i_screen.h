#pragma once

class Component;
class Label;

class IScreen {
 public:
  virtual ~IScreen() = default;

  virtual Component *root() const = 0;
  virtual Label *title() const = 0;
  virtual Component *content() const = 0;
};
