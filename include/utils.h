// ============= include/utils.h =============
#ifndef UTILS_H
#define UTILS_H

#include <stdarg.h>

typedef enum {
    LOG_DEBUG,
    LOG_INFO,
    LOG_WARN,
    LOG_ERROR
} log_level_t;

void utils_log(log_level_t level, const char *fmt, ...);
void utils_error(const char *fmt, ...);
void utils_msleep(unsigned int milliseconds);
unsigned long utils_get_timestamp_ms(void);
char* utils_safe_strncpy(char *dest, const char *src, size_t n);

#endif
