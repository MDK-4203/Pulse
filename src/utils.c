// ============= src/utils.c =============
#include "pulse.h"
#include "utils.h"
#include <time.h>
#include <stdarg.h>

void utils_log(log_level_t level, const char *fmt, ...) {
    const char *level_str;
    const char *color;
    switch (level) {
        case LOG_DEBUG: level_str = "DEBUG"; color = COLOR_BLUE; break;
        case LOG_INFO: level_str = "INFO"; color = COLOR_GREEN; break;
        case LOG_WARN: level_str = "WARN"; color = COLOR_YELLOW; break;
        case LOG_ERROR: level_str = "ERROR"; color = COLOR_RED; break;
        default: level_str = "UNKNOWN"; color = COLOR_RESET; break;
    }
    fprintf(stderr, "%s[%s]%s ", color, level_str, COLOR_RESET);
    va_list args;
    va_start(args, fmt);
    vfprintf(stderr, fmt, args);
    va_end(args);
    fprintf(stderr, "\n");
}

void utils_error(const char *fmt, ...) {
    fprintf(stderr, COLOR_RED "[ERROR] " COLOR_RESET);
    va_list args;
    va_start(args, fmt);
    vfprintf(stderr, fmt, args);
    va_end(args);
    fprintf(stderr, "\n");
}

void utils_msleep(unsigned int milliseconds) {
    struct timespec ts;
    ts.tv_sec = milliseconds / 1000;
    ts.tv_nsec = (milliseconds % 1000) * 1000000;
    nanosleep(&ts, NULL);
}

unsigned long utils_get_timestamp_ms(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (unsigned long)(ts.tv_sec * 1000 + ts.tv_nsec / 1000000);
}

char* utils_safe_strncpy(char *dest, const char *src, size_t n) {
    if (!dest || !src || n == 0) return dest;
    strncpy(dest, src, n - 1);
    dest[n - 1] = '\0';
    return dest;
}
