#include "logger.h"

#include <stdarg.h>

#ifdef __ZEPHYR__
#include <zephyr/logging/log.h>
#include <zephyr/sys/printk.h>
LOG_MODULE_REGISTER(k_watch_log, CONFIG_LOG_DEFAULT_LEVEL);
#else
#include <stdio.h>
#endif

Log::Level Log::default_level_ = Log::Level::kInfo;

void Log::set_default(Level level) { default_level_ = level; }

Log Log::make(const char *name) { return Log(name != nullptr ? name : "HAL"); }

void Log::set_level(Level level) {
  has_level_override_ = true;
  level_override_ = level;
}

void Log::debug(const char *fmt, ...) const {
  va_list args;
  va_start(args, fmt);
  write_v(Level::kDebug, fmt, args);
  va_end(args);
}

void Log::info(const char *fmt, ...) const {
  va_list args;
  va_start(args, fmt);
  write_v(Level::kInfo, fmt, args);
  va_end(args);
}

void Log::warn(const char *fmt, ...) const {
  va_list args;
  va_start(args, fmt);
  write_v(Level::kWarn, fmt, args);
  va_end(args);
}

void Log::error(const char *fmt, ...) const {
  va_list args;
  va_start(args, fmt);
  write_v(Level::kError, fmt, args);
  va_end(args);
}

Log::Log(const char *name)
    : name_(name != nullptr ? name : "HAL"), has_level_override_(false), level_override_(Level::kInfo) {}

void Log::write_v(Level level, const char *fmt, va_list args) const {
  const Level active_level = has_level_override_ ? level_override_ : default_level_;
  if (level < active_level || level == Level::kNone) {
    return;
  }

#ifdef __ZEPHYR__
  char buffer[256];
  vsnprintk(buffer, sizeof(buffer), fmt, args);

  switch (level) {
  case Level::kDebug:
    LOG_DBG("[%s] %s", name_, buffer);
    break;
  case Level::kInfo:
    LOG_INF("[%s] %s", name_, buffer);
    break;
  case Level::kWarn:
    LOG_WRN("[%s] %s", name_, buffer);
    break;
  case Level::kError:
    LOG_ERR("[%s] %s", name_, buffer);
    break;
  case Level::kNone:
    break;
  }
#else
  FILE *stream = level >= Level::kWarn ? stderr : stdout;
  fprintf(stream, "[%s] ", name_);
  vfprintf(stream, fmt, args);
  fputc('\n', stream);
  fflush(stream);
#endif
}
