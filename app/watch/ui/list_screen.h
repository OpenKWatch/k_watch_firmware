#pragma once

#include <functional>
#include <memory>
#include <string>
#include <vector>

#include "watch/ui/title_screen.h"

class ListScreen : public TitleScreen {
 public:
  using ComponentBuilder = std::function<std::vector<std::unique_ptr<Component>>(Component *parent)>;
  using OnItemSelect = std::function<void(size_t)>;

  ListScreen(lv_obj_t *parent, std::string title, ComponentBuilder component_builder, OnItemSelect on_item_select);

 private:
  void UpdateSelection(size_t selected_index);

  std::vector<std::unique_ptr<Component>> components_;
};
