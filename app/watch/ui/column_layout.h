#pragma once

#include <functional>
#include <memory>

#include "watch/ui/component.h"

class ColumnLayout : public Component {
 public:
  using OnSelectionChanged = std::function<void(size_t)>;
  using OnItemSelect = std::function<void(size_t)>;

  explicit ColumnLayout(Component *parent);
  void EnableKeyNavigation(lv_obj_t *event_source, size_t item_count, OnSelectionChanged on_selection_changed,
                           OnItemSelect on_item_select);

  static std::unique_ptr<ColumnLayout> Create(Component *parent);

 private:
  static void OnKeyEvent(lv_event_t *e);
  void HandleKey(uint32_t key);
  void NotifySelectionChanged() const;

  size_t selected_index_ = 0;
  size_t item_count_ = 0;
  OnSelectionChanged on_selection_changed_;
  OnItemSelect on_item_select_;
};
