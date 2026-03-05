#include "calendar_app.h"

#include "calendar_activity.h"

LV_IMAGE_DECLARE(calendar_app_icon);

void CalendarApp::OnCreate() { Start(std::make_unique<CalendarActivity>()); }

const lv_image_dsc_t *CalendarApp::get_icon() { return &calendar_app_icon; }

std::string CalendarApp::get_label() { return "Calendar"; }

uint32_t CalendarApp::get_flags() { return kFlagShowInLauncher; }

REGISTER_APP(Calendar);
