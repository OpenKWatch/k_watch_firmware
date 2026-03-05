#include "app.h"

App::App(AppId app_id, const std::string &name, ActivityId default_activity_id)
    : app_id_(app_id), name_(name), default_activity_id_(default_activity_id) {}
