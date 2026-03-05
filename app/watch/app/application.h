#pragma once

#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <vector>

#include "lvgl/lvgl.h"
#include "watch/app/i_activity.h"

class Application {
 public:
  static constexpr uint32_t kFlagShowInLauncher = 1u << 0;
  static constexpr uint32_t kFlagNotificationApp = 1u << 1;
  static constexpr uint32_t kFlagLauncherApp = 1u << 2;
  static constexpr uint32_t kFlagWatchfaceManager = 1u << 3;

  using Factory = std::function<std::unique_ptr<Application>()>;
  using ActivityPtr = std::unique_ptr<IActivity>;

  virtual ~Application() = default;
  virtual void OnCreate() = 0;
  virtual const lv_image_dsc_t *get_icon() { return nullptr; }
  virtual std::string get_label() { return ""; }
  virtual uint32_t get_flags() { return 0; }

  static bool Register(Factory factory);
  static const std::vector<Factory> &RegisteredApps();

 protected:
  void Start(ActivityPtr activity);
};

#if __ZEPHYR__
#include <zephyr/kernel.h>
#define REGISTER_APP(NAME)                                                      \
  extern "C" __used int init_function_##NAME(void) {                          \
    Application::Register([]() { return std::make_unique<NAME##App>(); });      \
    return 0;                                                                   \
  }                                                                             \
  SYS_INIT(init_function_##NAME, APPLICATION, 0);
#else
#define REGISTER_APP(NAME)                                                                                        \
  namespace {                                                                                                     \
  const bool __used kRegisteredApp##NAME = Application::Register([]() { return std::make_unique<NAME##App>(); }); \
  }
#endif /* __ZEPHYR__ */