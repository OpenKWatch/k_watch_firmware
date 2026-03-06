#include "calendar_activity.h"

#include <array>
#include <ctime>

#include "watch/hal/platfrom.h"
#include "watch/ui/title_screen.h"

namespace {
constexpr std::array<const char*, 12> kMonthNames = {
    "January", "February", "March",     "April",   "May",      "June",
    "July",    "August",   "September", "October", "November", "December",
};
constexpr std::array<const char*, 7> kWeekdayShortNames = {
    "Su", "Mo", "Tu", "We", "Th", "Fr", "Sa",
};
constexpr std::array<lv_coord_t, 8> kGridColumns = {
    LV_GRID_FR(1), LV_GRID_FR(1), LV_GRID_FR(1), LV_GRID_FR(1),
    LV_GRID_FR(1), LV_GRID_FR(1), LV_GRID_FR(1), LV_GRID_TEMPLATE_LAST,
};
constexpr std::array<lv_coord_t, 2> kWeekdayRows = {
    LV_GRID_FR(1),
    LV_GRID_TEMPLATE_LAST,
};
constexpr std::array<lv_coord_t, 7> kDayRows = {
    LV_GRID_FR(1), LV_GRID_FR(1), LV_GRID_FR(1), LV_GRID_FR(1), LV_GRID_FR(1), LV_GRID_FR(1), LV_GRID_TEMPLATE_LAST,
};

bool IsLeapYear(int year) { return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0); }

int DaysInMonth(int year, int month_index) {
  static constexpr std::array<int, 12> kDays = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
  if (month_index == 1) {
    return IsLeapYear(year) ? 29 : 28;
  }
  return kDays[month_index];
}

int FirstWeekdayOfMonth(int year, int month_index) {
  std::tm first_day = {};
  first_day.tm_year = year - 1900;
  first_day.tm_mon = month_index;
  first_day.tm_mday = 1;
  std::mktime(&first_day);
  return first_day.tm_wday;
}
}  // namespace

CalendarActivity::CalendarActivity() : Activity(kActivityId) {}

void CalendarActivity::OnCreateUI(lv_obj_t* root) {
  TitleScreen screen(root, "Calendar", [](Component* parent) -> std::unique_ptr<Component> {
    lv_obj_t* content = lv_obj_create(parent->object());
    lv_obj_set_size(content, lv_pct(100), lv_pct(100));
    lv_obj_set_style_pad_all(content, 0, LV_PART_MAIN);
    lv_obj_set_style_border_width(content, 0, LV_PART_MAIN);
    lv_obj_set_style_shadow_width(content, 0, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(content, LV_OPA_TRANSP, LV_PART_MAIN);
    return std::make_unique<Component>(content);
  });

  lv_obj_t* content_root = screen.content()->object();

  std::tm local_tm = {};
  if (!Platfrom::Instance().get_current_time(&local_tm)) {
    std::time_t now = std::time(nullptr);
    local_tm = *std::localtime(&now);
  }

  const int year = local_tm.tm_year + 1900;
  const int month_index = local_tm.tm_mon;
  const int today = local_tm.tm_mday;
  const int first_weekday = FirstWeekdayOfMonth(year, month_index);
  const int days_in_month = DaysInMonth(year, month_index);
  const int weeks = (first_weekday + days_in_month + 6) / 7;

  lv_obj_clear_flag(content_root, LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_set_scrollbar_mode(content_root, LV_SCROLLBAR_MODE_OFF);
  lv_obj_set_layout(content_root, LV_LAYOUT_FLEX);
  lv_obj_set_flex_flow(content_root, LV_FLEX_FLOW_COLUMN);
  lv_obj_set_flex_align(content_root, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_START);
  lv_obj_set_style_pad_all(content_root, 0, LV_PART_MAIN);
  lv_obj_set_style_pad_row(content_root, 4, LV_PART_MAIN);
  lv_obj_update_layout(content_root);

  lv_coord_t root_width = lv_obj_get_width(content_root);
  lv_coord_t root_height = lv_obj_get_height(content_root);
  if (root_width <= 0 || root_height <= 0) {
    lv_display_t* display = lv_obj_get_display(content_root);
    if (display != nullptr) {
      root_width = lv_display_get_horizontal_resolution(display);
      root_height = lv_display_get_vertical_resolution(display);
    }
  }

  const lv_coord_t content_height = LV_MAX(1, root_height - 8);
  const lv_coord_t weekday_gap = 0;
  const lv_coord_t day_gap = 2;
  const lv_coord_t month_title_height = 20;
  const lv_coord_t weekday_row_height = 20;
  const lv_coord_t day_grid_height = LV_MAX(14, content_height - month_title_height - weekday_row_height - 8);
  const lv_coord_t day_cell_height = LV_MAX(14, (day_grid_height - ((weeks - 1) * day_gap)) / weeks);

  lv_obj_t* month_title = lv_label_create(content_root);
  lv_label_set_text_fmt(month_title, "%s %d", kMonthNames[month_index], year);
  lv_obj_set_style_text_font(month_title, LV_FONT_DEFAULT, LV_PART_MAIN);
  lv_obj_set_style_text_align(month_title, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
  lv_obj_set_width(month_title, lv_pct(100));
  lv_obj_set_height(month_title, month_title_height);

  lv_obj_t* weekday_row = lv_obj_create(content_root);
  lv_obj_remove_style_all(weekday_row);
  lv_obj_set_size(weekday_row, lv_pct(100), weekday_row_height);
  lv_obj_set_layout(weekday_row, LV_LAYOUT_GRID);
  lv_obj_set_grid_dsc_array(weekday_row, kGridColumns.data(), kWeekdayRows.data());
  lv_obj_set_style_pad_column(weekday_row, weekday_gap, LV_PART_MAIN);

  for (size_t i = 0; i < kWeekdayShortNames.size(); ++i) {
    lv_obj_t* label = lv_label_create(weekday_row);
    lv_label_set_text(label, kWeekdayShortNames[i]);
    lv_label_set_long_mode(label, LV_LABEL_LONG_CLIP);
    lv_obj_set_size(label, lv_pct(100), lv_pct(100));
    lv_obj_set_style_text_align(label, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_style_text_letter_space(label, 0, LV_PART_MAIN);
    lv_obj_set_style_text_color(label, lv_palette_main(LV_PALETTE_GREY), LV_PART_MAIN);
    lv_obj_set_grid_cell(label, LV_GRID_ALIGN_STRETCH, static_cast<lv_coord_t>(i), 1, LV_GRID_ALIGN_CENTER, 0, 1);
  }

  lv_obj_t* day_grid = lv_obj_create(content_root);
  lv_obj_remove_style_all(day_grid);
  lv_obj_set_size(day_grid, lv_pct(100), day_grid_height);
  lv_obj_set_layout(day_grid, LV_LAYOUT_GRID);
  lv_obj_set_grid_dsc_array(day_grid, kGridColumns.data(), kDayRows.data());
  lv_obj_set_style_pad_row(day_grid, day_gap, LV_PART_MAIN);
  lv_obj_set_style_pad_column(day_grid, day_gap, LV_PART_MAIN);

  for (int day = 1; day <= days_in_month; ++day) {
    const int cell_index = first_weekday + day - 1;
    const int col = cell_index % 7;
    const int row = cell_index / 7;

    lv_obj_t* cell = lv_obj_create(day_grid);
    lv_obj_set_height(cell, day_cell_height);
    lv_obj_set_grid_cell(cell, LV_GRID_ALIGN_STRETCH, col, 1, LV_GRID_ALIGN_STRETCH, row, 1);
    lv_obj_set_style_radius(cell, 6, LV_PART_MAIN);
    lv_obj_set_style_border_width(cell, 0, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(cell, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_pad_all(cell, 0, LV_PART_MAIN);

    lv_obj_t* day_label = lv_label_create(cell);
    lv_obj_center(day_label);
    lv_label_set_text_fmt(day_label, "%d", day);

    if (day == today) {
      lv_obj_set_style_bg_opa(cell, LV_OPA_COVER, LV_PART_MAIN);
      lv_obj_set_style_bg_color(cell, lv_palette_main(LV_PALETTE_BLUE), LV_PART_MAIN);
      lv_obj_set_style_text_color(day_label, lv_color_white(), LV_PART_MAIN);
    }
  }
}
