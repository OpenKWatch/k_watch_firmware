#pragma once

#include <ctime>
#include <string>

class Platfrom {
 public:
  struct Notification {
    std::string app;
    std::string title;
    std::string message;
  };

  static Platfrom &Instance();

  int init_hal();
  bool get_time(struct tm *out_time) const;
  bool get_notifications(Notification *out_notification) const;

 private:
  Platfrom() = default;
};
