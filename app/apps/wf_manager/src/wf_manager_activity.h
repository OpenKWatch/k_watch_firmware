#pragma once

#include <functional>
#include <memory>
#include <vector>

#include "watch/app/activity.h"
#include "watch/app/i_watchface.h"

class WatchfaceManagerActivity : public Activity {
public:
  static constexpr uint32_t kActivityId = 2;

  WatchfaceManagerActivity();
  ~WatchfaceManagerActivity() override;

protected:
  bool ShouldHandleEscAsBack() const override { return false; }
  void OnCreateUI(lv_obj_t *root) override;
  void OnResume() override;
  void OnPause() override;

private:
  using WatchfaceFactory = std::function<std::unique_ptr<IWatchface>()>;

  std::unique_ptr<IWatchface> current_watchface_;
  lv_obj_t *watchface_container_ = nullptr;
  lv_timer_t *update_timer_ = nullptr;
  std::vector<WatchfaceFactory> watchface_factories_;
  size_t current_watchface_index_ = 0;

  static void OnKeyEvent(lv_event_t *e);
  static void OnTick(lv_timer_t *timer);
  void HandleKey(uint32_t key);
  void StartNotification();
  void StartLauncher();
  void NextWatchface();
  void LoadDefaultWatchface();
  void RenderWatchface();
  void StartUpdateTimer();
  void StopUpdateTimer();
};
