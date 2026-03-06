#include "digital_watchface.h"

#include "lvgl/lvgl.h"
#include "src/misc/lv_color.h"
#include "watch/hal/logger.h"
#include "watch/hal/platfrom.h"
#include "watch/ui/color.h"
#include "widgets/label/lv_label.h"

extern "C" {
extern const lv_font_t road_rage_30;
extern const lv_font_t notable_48;
extern const lv_font_t rubik_wet_paint_48;
extern const lv_font_t mr_dafoe_48;
extern const lv_font_t roboto_condensed_20;
extern const lv_font_t thu_phap_dai_tu_64;
}

DigitalWatchface::DigitalWatchface() = default;
DigitalWatchface::~DigitalWatchface() = default;

static const auto logger = Log::make("DigitalWatchface");

LV_IMAGE_DECLARE(digital_battery_1_icon);
LV_IMAGE_DECLARE(digital_battery_2_icon);
LV_IMAGE_DECLARE(digital_battery_3_icon);
LV_IMAGE_DECLARE(digital_battery_4_icon);

namespace {
const void* battery_icon_by_percent(uint8_t percent, bool is_charging) {
  (void)is_charging;

  if (percent <= 25) {
    return &digital_battery_1_icon;
  }
  if (percent <= 50) {
    return &digital_battery_2_icon;
  }
  if (percent <= 75) {
    return &digital_battery_3_icon;
  }
  return &digital_battery_4_icon;
}
}  // namespace

void DigitalWatchface::Render(lv_obj_t* root) {
  lv_obj_set_style_pad_all(root, 0, LV_PART_MAIN);
  lv_obj_set_style_bg_color(root, lv_color_white(), LV_PART_MAIN);
  lv_obj_set_style_bg_opa(root, LV_OPA_COVER, LV_PART_MAIN);
  lv_obj_set_flex_flow(root, LV_FLEX_FLOW_COLUMN);
  lv_obj_set_flex_align(root, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

  time_label_ = lv_label_create(root);
  lv_obj_set_style_text_font(time_label_, &thu_phap_dai_tu_64, LV_PART_MAIN);
  lv_obj_set_style_text_color(time_label_, kRed, LV_PART_MAIN);
  lv_label_set_text(time_label_, "00:00");

  date_label_ = lv_label_create(root);
  lv_obj_set_style_text_font(date_label_, &roboto_condensed_20, LV_PART_MAIN);
  lv_label_set_text(date_label_, "Mon, Jan 1");

  battery_icon_ = lv_image_create(root);
  lv_obj_add_flag(battery_icon_, LV_OBJ_FLAG_IGNORE_LAYOUT);
  lv_obj_align(battery_icon_, LV_ALIGN_TOP_RIGHT, -6, 6);

  battery_label_ = lv_label_create(root);
  lv_obj_add_flag(battery_label_, LV_OBJ_FLAG_IGNORE_LAYOUT);
  lv_obj_set_style_text_font(battery_label_, LV_FONT_DEFAULT, LV_PART_MAIN);
  lv_label_set_text(battery_label_, "90%");
  lv_obj_align_to(battery_label_, battery_icon_, LV_ALIGN_OUT_LEFT_MID, -4, 0);

  UpdateDisplay();
}

void DigitalWatchface::UpdateDisplay() {
  if (!time_label_) return;

  struct tm timeinfo{};
  if (!Platfrom::Instance().get_current_time(&timeinfo)) {
    logger.warn("Unable to get local time from HAL");
    return;
  }

  static char time_buf[16];
  strftime(time_buf, sizeof(time_buf), "%H:%M", &timeinfo);
  lv_label_set_text(time_label_, time_buf);

  if (date_label_) {
    static char date_buf[32];
    strftime(date_buf, sizeof(date_buf), "%a, %b %d", &timeinfo);
    lv_label_set_text(date_label_, date_buf);
  }

  if (battery_icon_) {
    const uint8_t battery_percent = Platfrom::Instance().get_battery_percent();
    const bool is_charging = Platfrom::Instance().is_charging();
    lv_image_set_src(battery_icon_, battery_icon_by_percent(battery_percent, is_charging));
    lv_label_set_text_fmt(battery_label_, "%d%%", battery_percent);
    lv_obj_align_to(battery_label_, battery_icon_, LV_ALIGN_OUT_LEFT_MID, -4, 0);
  }
}

void DigitalWatchface::Update() { UpdateDisplay(); }

void DigitalWatchface::Unload() {
  time_label_ = nullptr;
  date_label_ = nullptr;
  battery_icon_ = nullptr;
  battery_label_ = nullptr;
}

const char* DigitalWatchface::GetName() const { return "Digital"; }

REGISTER_WATCHFACE(DigitalWatchface);
