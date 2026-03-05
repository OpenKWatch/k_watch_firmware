#include "watch/ui/image.h"

Image::Image(Component *parent, const char *glyph) : Component(lv_obj_create(parent->object())) {
  lv_obj_set_size(object_, 24, 24);
  lv_obj_set_style_radius(object_, 4, LV_PART_MAIN);
  lv_obj_set_style_pad_all(object_, 0, LV_PART_MAIN);
  lv_obj_set_style_border_width(object_, 0, LV_PART_MAIN);
  lv_obj_set_style_shadow_width(object_, 0, LV_PART_MAIN);
  lv_obj_set_style_bg_opa(object_, LV_OPA_TRANSP, LV_PART_MAIN);

  lv_obj_t *label = lv_label_create(object_);
  lv_label_set_text(label, glyph);
  lv_obj_center(label);
}

std::unique_ptr<Image> Image::Create(Component *parent, const char *glyph) {
  return std::make_unique<Image>(parent, glyph);
}
