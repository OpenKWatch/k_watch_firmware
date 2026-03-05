#include "launcher_app.h"

#include "launcher_activity.h"

void LauncherApp::OnCreate() { Start(std::make_unique<LauncherActivity>()); }

uint32_t LauncherApp::get_flags() { return kFlagLauncherApp; }

REGISTER_APP(Launcher);
