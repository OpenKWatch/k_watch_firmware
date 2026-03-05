#include "health_app.h"

#include "health_activity.h"

LV_IMAGE_DECLARE(health_app_icon);

void HealthApp::OnCreate() { Start(std::make_unique<HealthActivity>()); }

const lv_image_dsc_t *HealthApp::get_icon() { return &health_app_icon; }

std::string HealthApp::get_label() { return "Health"; }

uint32_t HealthApp::get_flags() { return kFlagShowInLauncher; }

REGISTER_APP(Health);
