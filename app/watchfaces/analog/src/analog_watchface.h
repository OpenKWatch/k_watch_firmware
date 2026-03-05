#pragma once

#include "watch/app/i_watchface.h"

class AnalogWatchface : public IWatchface {
public:
  AnalogWatchface();
  ~AnalogWatchface() override;

  void Render(lv_obj_t *root) override;
  void Update() override;
  void Unload() override;

  const char *GetName() const override;

private:
  static constexpr lv_coord_t kDialSize = 148;
  static constexpr lv_coord_t kCenter = kDialSize / 2;

  lv_obj_t *face_ = nullptr;
  lv_obj_t *hour_hand_ = nullptr;
  lv_obj_t *minute_hand_ = nullptr;
  lv_obj_t *second_hand_ = nullptr;
  lv_obj_t *date_label_ = nullptr;

  lv_point_precise_t hour_points_[2]{};
  lv_point_precise_t minute_points_[2]{};
  lv_point_precise_t second_points_[2]{};

  void UpdateDisplay();
  void SetHandPoints(lv_point_precise_t points[2], double angle_radian, lv_coord_t length);
};
