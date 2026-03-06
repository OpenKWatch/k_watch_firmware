#pragma once

#include <cstdint>
#include <ctime>
#include <string>
#include <vector>

class Platfrom {
 public:
  struct Notification {
    std::string app;
    std::string title;
    std::string message;
  };

  static Platfrom& Instance();

  int init_hal();
  void process_events(uint32_t timeout_ms);
  bool get_current_time(struct tm* out_time) const;
  uint8_t get_battery_percent() const;
  bool is_charging() const;
  const std::vector<Notification>& get_notifications() const;

 private:
  bool increment_cached_time_by_minute();

  Platfrom() = default;

  struct tm cached_time_ = {};
  std::vector<Notification> notifications_;
  uint8_t battery_percent_ = 0;
  bool is_charging_ = false;
};
