#include "service.h"

#include "watch/hal/logger.h"

Service::Service(uint32_t service_id) : service_id_(service_id) {}

void Service::Start() {
  const auto logger = Log::make("Service");
  logger.debug("Service %u [Start]", service_id_);
  OnStart();
}

void Service::Stop() {
  const auto logger = Log::make("Service");
  logger.debug("Service %u [Stop]", service_id_);
  OnStop();
}
