#include "sim.h"

#include <ctime>

#ifdef __ZEPHYR__

bool hal_local_time(struct tm *out_time) {
  if (out_time == nullptr) {
    return false;
  }

  const time_t now = std::time(nullptr);
  const tm *local = std::localtime(&now);
  if (local == nullptr) {
    return false;
  }

  *out_time = *local;
  return true;
}

#endif
