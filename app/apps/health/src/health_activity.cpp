#include "health_activity.h"

#include "watch/ui/column_layout.h"
#include "watch/ui/screen.h"

HealthActivity::HealthActivity() : Activity(kActivityId) {}

void HealthActivity::OnCreateUI(lv_obj_t *root) {
  TitleScreen screen(root, "Health",
                     [](Component *parent) -> std::unique_ptr<Component> { return ColumnLayout::Create(parent); });

  lv_obj_set_scrollbar_mode(root, LV_SCROLLBAR_MODE_OFF);
  lv_obj_set_scrollbar_mode(screen.content()->object(), LV_SCROLLBAR_MODE_OFF);

  lv_obj_t *steps = lv_label_create(screen.content()->object());
  lv_label_set_text(steps, "Steps: 8,742");

  lv_obj_t *heart_rate = lv_label_create(screen.content()->object());
  lv_label_set_text(heart_rate, "Heart Rate: 76 bpm");

  lv_obj_t *sleep = lv_label_create(screen.content()->object());
  lv_label_set_text(sleep, "Sleep: 7h 18m");

  lv_obj_t *calories = lv_label_create(screen.content()->object());
  lv_label_set_text(calories, "Calories: 1,945 kcal");
}
