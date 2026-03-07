#include "app.h"

#include <errno.h>
#include <lvgl.h>
#include <sys/_stdint.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include <zephyr/sys/util.h>

#include "display/lv_display.h"

LOG_MODULE_REGISTER(ui_module, LOG_LEVEL_DBG);

LV_FONT_DECLARE(roboto_condensed_14);

static lv_display_t* disp;

int app_init(void) {
#if !IS_ENABLED(CONFIG_LV_Z_AUTO_INIT)
  lv_init();
#endif

  disp = lv_display_get_default();
  if (disp == NULL) {
    LOG_ERR("No default LVGL display");
    return -ENODEV;
  }
  LOG_INF("Using default LVGL display %p", disp);

#if LV_USE_THEME_DEFAULT
  lv_theme_t* theme = lv_theme_default_init(disp, lv_palette_main(LV_PALETTE_BLUE), lv_palette_main(LV_PALETTE_RED),
                                            false, &roboto_condensed_14);
  lv_display_set_theme(disp, theme);
#endif

  lv_indev_t* indev = lv_indev_get_next(NULL);
  int indev_count = 0;
  while (indev != NULL) {
    lv_indev_set_display(indev, disp);
    indev_count++;
    indev = lv_indev_get_next(indev);
  }
  LOG_INF("Rebound %d LVGL input device(s) to display %p", indev_count, disp);

  return 0;
}
