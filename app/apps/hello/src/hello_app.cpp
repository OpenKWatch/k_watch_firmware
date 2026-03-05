#include "hello_app.h"

#include "hello_activity.h"

LV_IMAGE_DECLARE(hello_kitty_icon);

void HelloApp::OnCreate() { Start(std::make_unique<HelloActivity>()); }

const lv_image_dsc_t *HelloApp::get_icon() { return &hello_kitty_icon; }

std::string HelloApp::get_label() { return "Hello"; }

uint32_t HelloApp::get_flags() { return kFlagShowInLauncher; }

REGISTER_APP(Hello);
