#include "word_watchface.h"

#include <cstdio>

#include "lvgl/lvgl.h"
#include "watch/hal/logger.h"
#include "watch/hal/platfrom.h"

namespace {
const auto logger = Log::make("WordWatchface");

const char *HourToWord(int hour_24) {
  static constexpr const char *kHourWords[] = {
      "twelve", "one",   "two",   "three", "four", "five",
      "six",    "seven", "eight", "nine",  "ten",  "eleven",
  };

  const int hour_12 = hour_24 % 12;
  return kHourWords[hour_12];
}

const char *MinuteToWordUnderTwenty(int minute) {
  static constexpr const char *kWords[] = {
      "zero",     "one",     "two",     "three",     "four",     "five",     "six",
      "seven",    "eight",   "nine",    "ten",       "eleven",   "twelve",   "thirteen",
      "fourteen", "fifteen", "sixteen", "seventeen", "eighteen", "nineteen",
  };
  return kWords[minute];
}

const char *MinuteTensWord(int minute) {
  static constexpr const char *kWords[] = {
      "", "", "twenty", "thirty", "forty", "fifty",
  };
  return kWords[minute / 10];
}

const char *MinuteOnesWord(int minute) {
  static constexpr const char *kWords[] = {
      "", "one", "two", "three", "four", "five", "six", "seven", "eight", "nine",
  };
  return kWords[minute % 10];
}

void MinuteToTwoLines(int minute, char *line_1, size_t line_1_size, char *line_2,
                      size_t line_2_size) {
  if (minute < 20) {
    std::snprintf(line_1, line_1_size, "%s", MinuteToWordUnderTwenty(minute));
    std::snprintf(line_2, line_2_size, "");
    return;
  }

  std::snprintf(line_1, line_1_size, "%s", MinuteTensWord(minute));
  std::snprintf(line_2, line_2_size, "%s", MinuteOnesWord(minute));
}
} // namespace

WordWatchface::WordWatchface() = default;
WordWatchface::~WordWatchface() = default;

void WordWatchface::Render(lv_obj_t *root) {
  lv_obj_set_scrollbar_mode(root, LV_SCROLLBAR_MODE_OFF);
  lv_obj_clear_flag(root, LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_set_style_pad_all(root, 0, LV_PART_MAIN);
  lv_obj_set_style_bg_color(root, lv_color_hex(0x000000), LV_PART_MAIN);
  lv_obj_set_style_bg_opa(root, LV_OPA_COVER, LV_PART_MAIN);

  hour_label_ = lv_label_create(root);
  lv_obj_set_style_text_font(hour_label_, &lv_font_montserrat_30, LV_PART_MAIN);
  lv_obj_set_style_text_color(hour_label_, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
  lv_obj_align(hour_label_, LV_ALIGN_LEFT_MID, 18, -24);

  minute_line_1_label_ = lv_label_create(root);
  lv_obj_set_style_text_font(minute_line_1_label_, &lv_font_montserrat_14, LV_PART_MAIN);
  lv_obj_set_style_text_color(minute_line_1_label_, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
  lv_obj_align_to(minute_line_1_label_, hour_label_, LV_ALIGN_OUT_BOTTOM_LEFT, 0, 0);

  minute_line_2_label_ = lv_label_create(root);
  lv_obj_set_style_text_font(minute_line_2_label_, &lv_font_montserrat_14, LV_PART_MAIN);
  lv_obj_set_style_text_color(minute_line_2_label_, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
  lv_obj_align_to(minute_line_2_label_, minute_line_1_label_, LV_ALIGN_OUT_BOTTOM_LEFT, 0, -2);

  UpdateDisplay();
}

void WordWatchface::UpdateDisplay() {
  if (!hour_label_ || !minute_line_1_label_ || !minute_line_2_label_) {
    return;
  }

  struct tm timeinfo{};
  if (!Platfrom::Instance().get_time(&timeinfo)) {
    logger.warn("Unable to get local time from HAL");
    return;
  }

  char minute_line_1[16] = {0};
  char minute_line_2[16] = {0};
  MinuteToTwoLines(timeinfo.tm_min, minute_line_1, sizeof(minute_line_1), minute_line_2,
                   sizeof(minute_line_2));

  lv_label_set_text(hour_label_, HourToWord(timeinfo.tm_hour));
  lv_label_set_text(minute_line_1_label_, minute_line_1);
  lv_label_set_text(minute_line_2_label_, minute_line_2);
}

void WordWatchface::Update() { UpdateDisplay(); }

void WordWatchface::Unload() {
  hour_label_ = nullptr;
  minute_line_1_label_ = nullptr;
  minute_line_2_label_ = nullptr;
}

const char *WordWatchface::GetName() const { return "Word"; }

REGISTER_WATCHFACE(WordWatchface);
