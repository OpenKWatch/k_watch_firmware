#include "noti_component.h"

#include "misc/lv_color.h"
#include "watch/ui/color.h"
#include "watch/ui/label.h"

namespace {
constexpr int32_t kNotificationItemHeight = 52;
}

NotiComponent::NotiComponent(Component *parent, const char *app_label, const char *preview_text)
    : Component(lv_obj_create(parent->object())) {
  lv_obj_set_width(object_, LV_PCT(100));
  lv_obj_set_height(object_, kNotificationItemHeight);
  lv_obj_set_style_border_width(object_, 1, LV_PART_MAIN);
  lv_obj_set_style_pad_all(object_, 4, LV_PART_MAIN);
  lv_obj_set_style_radius(object_, 8, LV_PART_MAIN);
  lv_obj_set_style_shadow_width(object_, 0, LV_PART_MAIN);

  lv_obj_set_flex_flow(object_, LV_FLEX_FLOW_COLUMN);
  lv_obj_set_style_pad_gap(object_, 2, LV_PART_MAIN);

  Label::Create(this, app_label);

  lv_obj_t *preview_label = lv_label_create(object_);
  lv_obj_set_width(preview_label, LV_PCT(100));
  lv_label_set_long_mode(preview_label, LV_LABEL_LONG_DOT);
  lv_label_set_text(preview_label, preview_text);

  set_hightlight(false);
}

void NotiComponent::set_hightlight(bool enabled) { SetHighlighted(enabled); }

void NotiComponent::SetHighlighted(bool enabled) {
  if (enabled) {
    lv_obj_set_style_bg_opa(object_, LV_OPA_100, LV_PART_MAIN);
    lv_obj_set_style_bg_color(object_, kBlue, LV_PART_MAIN);
  } else {
    lv_obj_set_style_bg_opa(object_, LV_OPA_TRANSP, LV_PART_MAIN);
  }
}

std::unique_ptr<NotiComponent> NotiComponent::Create(Component *parent, const char *app_label,
                                                     const char *preview_text) {
  return std::make_unique<NotiComponent>(parent, app_label, preview_text);
}
