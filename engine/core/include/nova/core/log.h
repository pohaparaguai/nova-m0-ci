#pragma once
#include <cstdio>
#include <cstdarg>

namespace nova::log {

inline void line(const char *level, const char *fmt, va_list a) {
    std::fprintf(stderr, "[%s] ", level);
    std::vfprintf(stderr, fmt, a);
    std::fprintf(stderr, "\n");
    std::fflush(stderr);
}
inline void info(const char *fmt, ...) { va_list a; va_start(a, fmt); line("info", fmt, a); va_end(a); }
inline void warn(const char *fmt, ...) { va_list a; va_start(a, fmt); line("warn", fmt, a); va_end(a); }
inline void err (const char *fmt, ...) { va_list a; va_start(a, fmt); line("err ", fmt, a); va_end(a); }

} // namespace nova::log
