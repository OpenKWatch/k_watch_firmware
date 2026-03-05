#pragma once

#include <cstdint>
#include <string>

class App {
public:
  using AppId = uint32_t;
  using ActivityId = uint32_t;

  explicit App(AppId app_id, const std::string &name, ActivityId default_activity_id);

  AppId id() const { return app_id_; }
  const std::string &name() const { return name_; }
  ActivityId default_activity_id() const { return default_activity_id_; }

  bool is_launcher() const { return is_launcher_; }
  bool is_noti() const { return is_noti_; }

  void set_launcher(bool val) { is_launcher_ = val; }
  void set_noti(bool val) { is_noti_ = val; }

private:
  AppId app_id_;
  std::string name_;
  ActivityId default_activity_id_;
  bool is_launcher_ = false;
  bool is_noti_ = false;
};
