#include "hello_activity.h"

#include "watch/hal/logger.h"

LV_IMAGE_DECLARE(hello_image);

HelloActivity::HelloActivity() : Activity(kActivityId) {}

void HelloActivity::OnCreateUI(lv_obj_t *root) {
  const auto logger = Log::make("HelloActivity");
  logger.info("Building Hello UI");

  lv_obj_t *image = lv_image_create(root);
  lv_image_set_src(image, &hello_image);
  lv_obj_center(image);
}
