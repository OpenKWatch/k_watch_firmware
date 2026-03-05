#include "watch/app/application.h"
#include "watch/hal/logger.h"
#include "watch/system/system.h"

namespace {
const auto logger = Log::make("SystemBootstrap");
}

void SystemApp_Bootstrap() {
  auto watchface_app = System::Instance().CreateAppByFlag(Application::kFlagWatchfaceManager);
  if (!watchface_app) {
    logger.error("Watchface manager app not found");
    return;
  }

  watchface_app->OnCreate();
}
