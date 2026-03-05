#pragma once

#include <cstdint>

#include "i_activity.h"
#include "lvgl/lvgl.h"

class Activity : public IActivity {
public:
  explicit Activity(uint32_t activity_id);
  ~Activity() override = default;

  uint32_t id() const { return activity_id_; }

  // IActivity overrides
  void OnCreate() override;
  void OnStart() override;
  void OnResume() override;
  void OnPause() override;
  void OnStop() override;
  void OnDestroy() override;

protected:
  virtual bool ShouldHandleEscAsBack() const { return true; }
  virtual void OnCreateUI(lv_obj_t *root) = 0;
  lv_obj_t *root() const { return root_; }

private:
  static void OnSystemKeyEvent(lv_event_t *e);
  void HandleSystemKey(uint32_t key);

  uint32_t activity_id_;
  lv_obj_t *root_ = nullptr;
};
