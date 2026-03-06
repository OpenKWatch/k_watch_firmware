#pragma once

#include "watch/app/i_watchface.h"

class DigitalWatchface : public IWatchface {
 public:
  DigitalWatchface();
  ~DigitalWatchface() override;

  void Render(lv_obj_t* root) override;
  void Update() override;
  void Unload() override;

  const char* GetName() const override;

 private:
  lv_obj_t* time_label_ = nullptr;
  lv_obj_t* date_label_ = nullptr;
  lv_obj_t* battery_icon_ = nullptr;
  lv_obj_t* battery_label_ = nullptr;

  void UpdateDisplay();
};
