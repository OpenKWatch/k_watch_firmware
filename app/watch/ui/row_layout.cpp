#include "watch/ui/row_layout.h"

RowLayout::RowLayout(Component *parent) : Component(lv_obj_create(parent->object())) {
  lv_obj_set_width(object_, LV_PCT(100));
  lv_obj_set_height(object_, LV_SIZE_CONTENT);
  lv_obj_set_flex_flow(object_, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(object_, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
  lv_obj_set_style_pad_all(object_, 6, LV_PART_MAIN);
  lv_obj_set_style_pad_gap(object_, 6, LV_PART_MAIN);
  lv_obj_set_style_border_width(object_, 0, LV_PART_MAIN);
  lv_obj_set_style_shadow_width(object_, 0, LV_PART_MAIN);
  lv_obj_set_style_bg_opa(object_, LV_OPA_TRANSP, LV_PART_MAIN);
}

std::unique_ptr<RowLayout> RowLayout::Create(Component *parent) {
  return std::make_unique<RowLayout>(parent);
}
