#include "analog_watchface.h"

#include <cmath>

#include "lvgl/lvgl.h"
#include "watch/hal/logger.h"
#include "watch/hal/sim.h"

namespace {
constexpr double kPi = 3.14159265358979323846;
const auto logger = Log::make("AnalogWatchface");
} // namespace

AnalogWatchface::AnalogWatchface() = default;
AnalogWatchface::~AnalogWatchface() = default;

void AnalogWatchface::Render(lv_obj_t *root) {
  lv_obj_set_scrollbar_mode(root, LV_SCROLLBAR_MODE_OFF);
  lv_obj_clear_flag(root, LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_set_style_pad_all(root, 0, LV_PART_MAIN);

  face_ = lv_obj_create(root);
  lv_obj_set_size(face_, kDialSize, kDialSize);
  lv_obj_align(face_, LV_ALIGN_CENTER, 0, -10);
  lv_obj_set_scrollbar_mode(face_, LV_SCROLLBAR_MODE_OFF);
  lv_obj_clear_flag(face_, LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_set_style_pad_all(face_, 0, LV_PART_MAIN);
  lv_obj_set_style_radius(face_, LV_RADIUS_CIRCLE, LV_PART_MAIN);
  lv_obj_set_style_bg_opa(face_, LV_OPA_TRANSP, LV_PART_MAIN);
  lv_obj_set_style_border_width(face_, 2, LV_PART_MAIN);

  hour_hand_ = lv_line_create(face_);
  lv_obj_set_size(hour_hand_, kDialSize, kDialSize);
  lv_obj_set_style_line_width(hour_hand_, 5, LV_PART_MAIN);
  lv_obj_set_style_line_rounded(hour_hand_, true, LV_PART_MAIN);
  lv_line_set_points(hour_hand_, hour_points_, 2);

  minute_hand_ = lv_line_create(face_);
  lv_obj_set_size(minute_hand_, kDialSize, kDialSize);
  lv_obj_set_style_line_width(minute_hand_, 3, LV_PART_MAIN);
  lv_obj_set_style_line_rounded(minute_hand_, true, LV_PART_MAIN);
  lv_line_set_points(minute_hand_, minute_points_, 2);

  second_hand_ = lv_line_create(face_);
  lv_obj_set_size(second_hand_, kDialSize, kDialSize);
  lv_obj_set_style_line_width(second_hand_, 2, LV_PART_MAIN);
  lv_obj_set_style_line_rounded(second_hand_, true, LV_PART_MAIN);
  lv_line_set_points(second_hand_, second_points_, 2);

  date_label_ = lv_label_create(root);
  lv_obj_set_style_text_font(date_label_, &lv_font_montserrat_14, LV_PART_MAIN);
  lv_obj_align(date_label_, LV_ALIGN_BOTTOM_MID, 0, -2);

  UpdateDisplay();
}

void AnalogWatchface::SetHandPoints(lv_point_precise_t points[2], double angle_radian,
                                    lv_coord_t length) {
  points[0].x = kCenter;
  points[0].y = kCenter;
  points[1].x = static_cast<lv_value_precise_t>(kCenter + std::sin(angle_radian) * length);
  points[1].y = static_cast<lv_value_precise_t>(kCenter - std::cos(angle_radian) * length);
}

void AnalogWatchface::UpdateDisplay() {
  if (!face_ || !hour_hand_ || !minute_hand_ || !second_hand_) {
    return;
  }

  struct tm timeinfo {};
  if (!hal_local_time(&timeinfo)) {
    logger.warn("Unable to get local time from HAL");
    return;
  }

  const double second_angle = 2.0 * kPi * (static_cast<double>(timeinfo.tm_sec) / 60.0);
  const double minute_angle =
      2.0 * kPi *
      ((static_cast<double>(timeinfo.tm_min) + static_cast<double>(timeinfo.tm_sec) / 60.0) / 60.0);
  const double hour_angle =
      2.0 * kPi *
      ((static_cast<double>(timeinfo.tm_hour % 12) + static_cast<double>(timeinfo.tm_min) / 60.0) /
       12.0);

  SetHandPoints(hour_points_, hour_angle, kDialSize * 28 / 100);
  SetHandPoints(minute_points_, minute_angle, kDialSize * 38 / 100);
  SetHandPoints(second_points_, second_angle, kDialSize * 42 / 100);

  lv_line_set_points(hour_hand_, hour_points_, 2);
  lv_line_set_points(minute_hand_, minute_points_, 2);
  lv_line_set_points(second_hand_, second_points_, 2);

  if (date_label_) {
    static char date_buf[32];
    strftime(date_buf, sizeof(date_buf), "%a, %b %d", &timeinfo);
    lv_label_set_text(date_label_, date_buf);
  }
}

void AnalogWatchface::Update() { UpdateDisplay(); }

void AnalogWatchface::Unload() {
  face_ = nullptr;
  hour_hand_ = nullptr;
  minute_hand_ = nullptr;
  second_hand_ = nullptr;
  date_label_ = nullptr;
}

const char *AnalogWatchface::GetName() const { return "Analog"; }

REGISTER_WATCHFACE(AnalogWatchface);
