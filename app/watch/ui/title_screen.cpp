#include "watch/ui/title_screen.h"

static const auto kGreen = lv_color_make(0x00, 0xFF, 0x00);

TitleScreen::TitleScreen(lv_obj_t *parent, std::string title, ContentBuilder content_builder)
    : root_(std::make_unique<Component>(parent)) {
  lv_obj_set_flex_flow(parent, LV_FLEX_FLOW_COLUMN);
  lv_obj_set_flex_align(parent, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START);
  lv_obj_set_style_pad_all(parent, 8, LV_PART_MAIN);
  lv_obj_set_style_pad_gap(parent, 6, LV_PART_MAIN);
  lv_obj_set_style_border_width(parent, 0, LV_PART_MAIN);
  lv_obj_set_style_shadow_width(parent, 0, LV_PART_MAIN);

  title_ = Label::Create(root_.get(), title.c_str());
  lv_obj_set_width(title_->object(), lv_pct(100));
  lv_obj_set_style_bg_opa(title_->object(), LV_OPA_COVER, LV_PART_MAIN);
  lv_obj_set_style_bg_color(title_->object(), kGreen, LV_PART_MAIN);
  lv_obj_set_style_text_align(title_->object(), LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
  lv_obj_set_style_pad_top(title_->object(), 4, LV_PART_MAIN);
  lv_obj_set_style_pad_bottom(title_->object(), 4, LV_PART_MAIN);
  content_ = content_builder(root_.get());
}
