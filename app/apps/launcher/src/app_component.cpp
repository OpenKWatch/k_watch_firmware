#include "app_component.h"

#include "watch/ui/label.h"
#include "watch/ui/row_layout.h"

namespace {
constexpr lv_coord_t kIconSize = 32;
}

AppComponent::AppComponent(Component *parent, const void *icon_src, const char *app_label) : Component(nullptr) {
  auto row = RowLayout::Create(parent);
  object_ = row->object();
  lv_obj_set_style_pad_all(object_, 4, LV_PART_MAIN);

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

  set_hightlight(false);
}

void AppComponent::set_hightlight(bool enabled) { SetHighlighted(enabled); }

void AppComponent::SetHighlighted(bool enabled) {
  if (enabled) {
    lv_obj_set_style_bg_opa(object_, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_bg_color(object_, lv_palette_main(LV_PALETTE_BLUE), LV_PART_MAIN);
  } else {
    lv_obj_set_style_bg_opa(object_, LV_OPA_TRANSP, LV_PART_MAIN);
  }
}

std::unique_ptr<AppComponent> AppComponent::Create(Component *parent, const void *icon_src, const char *app_label) {
  return std::make_unique<AppComponent>(parent, icon_src, app_label);
}
