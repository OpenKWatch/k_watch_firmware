#include "watch/ui/list_item.h"

#include "watch/ui/color.h"

ListItem::ListItem(lv_obj_t* object) : Component(object) { SetHighlighted(false); }

void ListItem::SetHighlighted(bool enabled) {
  if (object_ == nullptr) {
    return;
  }

  lv_obj_set_style_pad_all(object_, 4, LV_PART_MAIN);

  if (enabled) {
    lv_obj_set_style_bg_opa(object_, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_bg_color(object_, kGreen, LV_PART_MAIN);
  } else {
    lv_obj_set_style_bg_opa(object_, LV_OPA_TRANSP, LV_PART_MAIN);
  }

  lv_obj_invalidate(object_);
}