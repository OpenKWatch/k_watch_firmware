#include "wf_manager_app.h"

#include "wf_manager_activity.h"

void WatchfaceManagerApp::OnCreate() { Start(std::make_unique<WatchfaceManagerActivity>()); }

uint32_t WatchfaceManagerApp::get_flags() { return kFlagWatchfaceManager; }

REGISTER_APP(WatchfaceManager);
