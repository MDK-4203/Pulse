// ============= include/pulse.h =============
#ifndef PULSE_H
#define PULSE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <signal.h>
#include <errno.h>
#include <sys/types.h>

#define PULSE_VERSION "1.0.0"
#define PULSE_NAME "Pulse Process Controller"
#define MAX_PROCESSES 512
#define REFRESH_INTERVAL_MS 1000
#define UI_REFRESH_INTERVAL_MS 500

extern volatile sig_atomic_t g_running;
extern volatile sig_atomic_t g_input_mode;

#define COLOR_RESET   "\033[0m"
#define COLOR_BOLD    "\033[1m"
#define COLOR_RED     "\033[31m"
#define COLOR_GREEN   "\033[32m"
#define COLOR_YELLOW  "\033[33m"
#define COLOR_BLUE    "\033[34m"
#define COLOR_CYAN    "\033[36m"

int pulse_init(void);
void pulse_cleanup(void);
void signal_handler(int signum);

#endif
