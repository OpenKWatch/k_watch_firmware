#include "digital_watchface.h"

#include "lvgl/lvgl.h"
#include "src/misc/lv_color.h"
#include "watch/hal/logger.h"
#include "watch/hal/platfrom.h"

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

void DigitalWatchface::Render(lv_obj_t* root) {
  lv_obj_set_style_pad_all(root, 0, LV_PART_MAIN);
  lv_obj_set_style_bg_color(root, lv_color_white(), LV_PART_MAIN);
  lv_obj_set_style_bg_opa(root, LV_OPA_COVER, LV_PART_MAIN);
  lv_obj_set_flex_flow(root, LV_FLEX_FLOW_COLUMN);
  lv_obj_set_flex_align(root, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

  time_label_ = lv_label_create(root);
  lv_obj_set_style_text_font(time_label_, &thu_phap_dai_tu_64, LV_PART_MAIN);
  lv_label_set_text(time_label_, "00:00");

  date_label_ = lv_label_create(root);
  lv_obj_set_style_text_font(date_label_, &roboto_condensed_20, LV_PART_MAIN);
  lv_label_set_text(date_label_, "Mon, Jan 1");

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
}

void DigitalWatchface::Update() { UpdateDisplay(); }

void DigitalWatchface::Unload() {
  time_label_ = nullptr;
  date_label_ = nullptr;
}

const char* DigitalWatchface::GetName() const { return "Digital"; }

REGISTER_WATCHFACE(DigitalWatchface);
