#include "notification_detail_activity.h"

#include <utility>

#include "watch/ui/column_layout.h"
#include "watch/ui/screen.h"

NotificationDetailActivity::NotificationDetailActivity(std::string title, std::string content)
    : Activity(kActivityId), title_(std::move(title)), content_(std::move(content)) {}

void NotificationDetailActivity::OnCreateUI(lv_obj_t *root) {
  TitleScreen screen(root, title_,
                     [](Component *parent) -> std::unique_ptr<Component> { return ColumnLayout::Create(parent); });

  lv_obj_set_scrollbar_mode(root, LV_SCROLLBAR_MODE_OFF);
  lv_obj_set_scrollbar_mode(screen.content()->object(), LV_SCROLLBAR_MODE_OFF);

  lv_obj_t *content_label = lv_label_create(screen.content()->object());
  lv_obj_set_width(content_label, LV_PCT(100));
  lv_label_set_long_mode(content_label, LV_LABEL_LONG_WRAP);
  lv_label_set_text(content_label, content_.c_str());
}
