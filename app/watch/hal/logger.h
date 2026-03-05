#ifndef HAL_LOGGER_H
#define HAL_LOGGER_H

#ifdef __cplusplus
#include <stdarg.h>

class Log {
public:
  enum class Level {
    kDebug = 0,
    kInfo,
    kWarn,
    kError,
    kNone,
  };

  static void set_default(Level level);
  static Log make(const char *name);

  void set_level(Level level);
  void debug(const char *fmt, ...) const;
  void info(const char *fmt, ...) const;
  void warn(const char *fmt, ...) const;
  void error(const char *fmt, ...) const;

private:
  explicit Log(const char *name);

  void write_v(Level level, const char *fmt, va_list args) const;

  static Level default_level_;
  const char *name_;
  bool has_level_override_;
  Level level_override_;
};

#endif

#endif // HAL_LOGGER_H
