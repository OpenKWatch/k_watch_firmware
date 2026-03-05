#pragma once

#include <functional>
#include <memory>
#include <string>

#include "watch/ui/component.h"
#include "watch/ui/i_screen.h"
#include "watch/ui/label.h"

class TitleScreen : public IScreen {
 public:
  using ContentBuilder = std::function<std::unique_ptr<Component>(Component *parent)>;

  TitleScreen(lv_obj_t *parent, std::string title, ContentBuilder content_builder);
  ~TitleScreen() override = default;

  Component *root() const override { return root_.get(); }
  Label *title() const override { return title_.get(); }
  Component *content() const override { return content_.get(); }

 private:
  std::unique_ptr<Component> root_;
  std::unique_ptr<Label> title_;
  std::unique_ptr<Component> content_;
};
