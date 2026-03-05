#include "watch/ui/column_layout.h"

ColumnLayout::ColumnLayout(Component *parent) : Component(lv_obj_create(parent->object())) {
  lv_obj_set_width(object_, LV_PCT(100));
  lv_obj_set_height(object_, LV_SIZE_CONTENT);
  lv_obj_set_flex_flow(object_, LV_FLEX_FLOW_COLUMN);
  lv_obj_set_flex_align(object_, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START);
  lv_obj_set_style_pad_all(object_, 0, LV_PART_MAIN);
  lv_obj_set_style_pad_gap(object_, 4, LV_PART_MAIN);
  lv_obj_set_style_border_width(object_, 0, LV_PART_MAIN);
  lv_obj_set_style_shadow_width(object_, 0, LV_PART_MAIN);
  lv_obj_set_style_bg_opa(object_, LV_OPA_TRANSP, LV_PART_MAIN);
}

void ColumnLayout::EnableKeyNavigation(lv_obj_t *event_source, size_t item_count,
                                       OnSelectionChanged on_selection_changed, OnItemSelect on_item_select) {
  item_count_ = item_count;
  on_selection_changed_ = std::move(on_selection_changed);
  on_item_select_ = std::move(on_item_select);

  if (item_count_ == 0) {
    return;
  }

  if (selected_index_ >= item_count_) {
    selected_index_ = item_count_ - 1;
  }

  lv_obj_add_event_cb(event_source, OnKeyEvent, LV_EVENT_KEY, this);
  NotifySelectionChanged();
}

void ColumnLayout::OnKeyEvent(lv_event_t *e) {
  auto *layout = static_cast<ColumnLayout *>(lv_event_get_user_data(e));
  if (layout == nullptr) {
    return;
  }

  layout->HandleKey(lv_event_get_key(e));
}

void ColumnLayout::HandleKey(uint32_t key) {
  if (item_count_ == 0) {
    return;
  }

  switch (key) {
    case LV_KEY_UP:
      selected_index_ = (selected_index_ == 0) ? item_count_ - 1 : selected_index_ - 1;
      NotifySelectionChanged();
      break;
    case LV_KEY_DOWN:
      selected_index_ = (selected_index_ + 1) % item_count_;
      NotifySelectionChanged();
      break;
    case LV_KEY_ENTER:
      if (on_item_select_) {
        on_item_select_(selected_index_);
      }
      break;
    default:
      break;
  }
}

void ColumnLayout::NotifySelectionChanged() const {
  if (on_selection_changed_) {
    on_selection_changed_(selected_index_);
  }
}

std::unique_ptr<ColumnLayout> ColumnLayout::Create(Component *parent) { return std::make_unique<ColumnLayout>(parent); }
