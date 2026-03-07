#include "watch/ui/list_screen.h"

#include <utility>

#include "watch/ui/column_layout.h"

ListScreen::ListScreen(lv_obj_t* parent, std::string title, ComponentBuilder component_builder,
                       OnItemSelect on_item_select)
    : TitleScreen(parent, std::move(title),
                  [](Component* root) -> std::unique_ptr<Component> { return ColumnLayout::Create(root); }) {
  components_ = component_builder(content());

  auto* layout = dynamic_cast<ColumnLayout*>(content());
  if (layout == nullptr) {
    return;
  }

  lv_obj_set_flex_grow(layout->object(), 1);
  lv_obj_set_width(layout->object(), LV_PCT(100));
  lv_obj_set_scrollbar_mode(layout->object(), LV_SCROLLBAR_MODE_OFF);

  layout->EnableKeyNavigation(
      parent, components_.size(), [this](size_t selected_index) { UpdateSelection(selected_index); },
      std::move(on_item_select));
}

void ListScreen::UpdateSelection(size_t selected_index) {
  for (size_t i = 0; i < components_.size(); ++i) {
    components_[i]->SetHighlighted(i == selected_index);
  }

  if (selected_index < components_.size()) {
    lv_obj_scroll_to_view(components_[selected_index]->object(), LV_ANIM_OFF);
    lv_obj_invalidate(components_[selected_index]->object());
  }

  lv_obj_invalidate(content()->object());
}
