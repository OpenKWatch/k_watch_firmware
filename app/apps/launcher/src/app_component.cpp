#include "app_component.h"

#include "watch/ui/label.h"

namespace {
constexpr lv_coord_t kIconSize = 32;
}

AppComponent::AppComponent(Component *parent, const void *icon_src, const char *app_label)
    : ListItem(lv_obj_create(parent->object())) {
  lv_obj_set_width(object_, LV_PCT(100));
  lv_obj_set_height(object_, LV_SIZE_CONTENT);
  lv_obj_set_flex_flow(object_, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(object_, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
  lv_obj_set_style_pad_all(object_, 4, LV_PART_MAIN);
  lv_obj_set_style_pad_gap(object_, 6, LV_PART_MAIN);
  lv_obj_set_style_border_width(object_, 0, LV_PART_MAIN);
  lv_obj_set_style_shadow_width(object_, 0, LV_PART_MAIN);
  lv_obj_set_style_bg_opa(object_, LV_OPA_TRANSP, LV_PART_MAIN);

  lv_obj_t *icon = lv_image_create(object_);
  lv_image_set_src(icon, icon_src);
  lv_obj_set_size(icon, kIconSize, kIconSize);
  lv_image_set_inner_align(icon, LV_IMAGE_ALIGN_CENTER);

  lv_image_header_t header;
  if (lv_image_decoder_get_info(icon_src, &header) == LV_RESULT_OK && header.w > 0 && header.h > 0) {
    const uint32_t scale_x = (static_cast<uint32_t>(kIconSize) * LV_SCALE_NONE) / header.w;
    const uint32_t scale_y = (static_cast<uint32_t>(kIconSize) * LV_SCALE_NONE) / header.h;
    const uint32_t scale = LV_MIN(scale_x, scale_y);
    lv_image_set_scale(icon, scale);
  }

  Label::Create(this, app_label);
}

std::unique_ptr<AppComponent> AppComponent::Create(Component *parent, const void *icon_src, const char *app_label) {
  return std::make_unique<AppComponent>(parent, icon_src, app_label);
}
