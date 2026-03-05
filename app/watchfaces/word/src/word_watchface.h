#pragma once

#include "watch/app/i_watchface.h"

class WordWatchface : public IWatchface {
public:
  WordWatchface();
  ~WordWatchface() override;

  void Render(lv_obj_t *root) override;
  void Update() override;
  void Unload() override;

  const char *GetName() const override;

private:
  lv_obj_t *hour_label_ = nullptr;
  lv_obj_t *minute_line_1_label_ = nullptr;
  lv_obj_t *minute_line_2_label_ = nullptr;

  void UpdateDisplay();
};
