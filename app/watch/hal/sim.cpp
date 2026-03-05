#include "sim.h"

#include <ctime>

#include "logger.h"

namespace {

class Platform {
public:
  static Platform &Instance() {
    static Platform platform;
    return platform;
  }

  lv_display_t *Init(int32_t w, int32_t h) {
    logger_.info("Initializing simulator HAL (%ldx%ld)", (long)w, (long)h);

    lv_group_set_default(lv_group_create());

    lv_display_t *disp = lv_sdl_window_create(w, h);

    lv_indev_t *keyboard = lv_sdl_keyboard_create();
    lv_indev_set_display(keyboard, disp);
    lv_indev_set_group(keyboard, lv_group_get_default());
    keyboard_read_cb_ = lv_indev_get_read_cb(keyboard);
    lv_indev_set_read_cb(keyboard, KeyboardReadProxy);

    logger_.info("HAL initialized successfully");

    return disp;
  }

  void SetButtonEventCallback(hal_button_event_cb_t callback, void *user_data) {
    button_callback_ = callback;
    button_callback_user_data_ = user_data;
  }

  time_t TimeNow() const { return std::time(nullptr); }

  bool LocalTime(struct tm *out_time) const {
    if (out_time == nullptr) {
      return false;
    }

    const time_t now = TimeNow();
    return localtime_r(&now, out_time) != nullptr;
  }

private:
  Platform() = default;

  static void KeyboardReadProxy(lv_indev_t *indev, lv_indev_data_t *data) {
    Instance().HandleKeyboardRead(indev, data);
  }

  static bool IsSupportedKey(uint32_t key) {
    switch (key) {
    case LV_KEY_ENTER:
    case LV_KEY_ESC:
    case LV_KEY_UP:
    case LV_KEY_DOWN:
      return true;
    default:
      return false;
    }
  }

  void NotifyButton(uint32_t key, bool pressed) const {
    logger_.info("Button event: key=%u, pressed=%d", key, pressed);
    if (button_callback_) {
      button_callback_(key, pressed, button_callback_user_data_);
    }
  }

  void HandleKeyboardRead(lv_indev_t *indev, lv_indev_data_t *data) const {
    if (keyboard_read_cb_ == nullptr) {
      data->state = LV_INDEV_STATE_RELEASED;
      data->key = 0;
      data->continue_reading = false;
      return;
    }

    keyboard_read_cb_(indev, data);

    if (IsSupportedKey(data->key)) {
      NotifyButton(data->key, data->state == LV_INDEV_STATE_PRESSED);
    }
  }

  hal_button_event_cb_t button_callback_ = nullptr;
  void *button_callback_user_data_ = nullptr;
  lv_indev_read_cb_t keyboard_read_cb_ = nullptr;
  const Log logger_ = Log::make("HAL");
};

} // namespace

lv_display_t *hal_init(int32_t w, int32_t h) { return Platform::Instance().Init(w, h); }

void hal_set_button_event_callback(hal_button_event_cb_t callback, void *user_data) {
  Platform::Instance().SetButtonEventCallback(callback, user_data);
}

time_t hal_time_now() { return Platform::Instance().TimeNow(); }

bool hal_local_time(struct tm *out_time) { return Platform::Instance().LocalTime(out_time); }
