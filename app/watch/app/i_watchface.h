#pragma once

#include <functional>
#include <memory>
#include <utility>
#include <vector>

#include "lvgl/lvgl.h"

class IWatchface {
public:
  using Factory = std::function<std::unique_ptr<IWatchface>()>;

  virtual ~IWatchface() = default;

  // Render the watchface UI on the given root container
  // root: parent LVGL object where watchface should render its components
  virtual void Render(lv_obj_t *root) = 0;

  // Optional: update watchface display (e.g., update time)
  virtual void Update() {}

  // Optional: cleanup when watchface is unloaded
  virtual void Unload() {}

  // Get watchface name/id
  virtual const char *GetName() const = 0;

  static bool Register(Factory factory) {
    watchface_factories().push_back(std::move(factory));
    return true;
  }

  static const std::vector<Factory> &RegisteredWatchfaces() { return watchface_factories(); }

private:
  static std::vector<Factory> &watchface_factories() {
    static std::vector<Factory> factories;
    return factories;
  }
};

#define REGISTER_WATCHFACE(NAME)                                                                   \
  namespace {                                                                                      \
  const bool kRegisteredWatchface##NAME =                                                          \
      IWatchface::Register([]() { return std::make_unique<NAME>(); });                             \
  }
