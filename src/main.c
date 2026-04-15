// ============= src/main.c =============
#include "pulse.h"
#include "process.h"
#include "procfs.h"
#include "scheduler.h"
#include "ui.h"
#include "input.h"
#include "sync.h"
#include <sys/wait.h>
#include "utils.h"

volatile sig_atomic_t g_running = 1;
volatile sig_atomic_t g_input_mode = 0;
static process_table_t g_process_table;
static pthread_t scanner_thread;
static pthread_t ui_thread;
static pthread_t control_thread;

void child_signal_handler(int signum) {
    (void)signum;
    while (waitpid(-1, NULL, WNOHANG) > 0);
}

void signal_handler(int signum) {
    if (signum == SIGINT || signum == SIGTERM) {
        g_running = 0;
    }
}

void* scanner_thread_func(void *arg) {
    (void)arg;
    while (g_running) {
        sync_wrlock_process_table();
        procfs_scan_processes(&g_process_table);
        sync_unlock_process_table();
        utils_msleep(REFRESH_INTERVAL_MS);
    }
    return NULL;
}

void* ui_thread_func(void *arg) {
    (void)arg;
    while (g_running) {
        if (!g_input_mode) {
            ui_clear_screen();
            ui_render_header();
            sync_rdlock_process_table();
            ui_render_process_table(&g_process_table);
            sync_unlock_process_table();
            ui_render_menu();
        }
        utils_msleep(UI_REFRESH_INTERVAL_MS);
    }
    return NULL;
}

void* control_thread_func(void *arg) {
    (void)arg;
    while (g_running) {
        int cmd_type;
        pid_t pid;
        int param;
        if (sync_get_command(&cmd_type, &pid, &param) == 0) {
            switch (cmd_type) {
                case CMD_CHANGE_PRIORITY:
                    if (scheduler_set_priority(pid, param) == 0) {
                        ui_render_status("Priority changed successfully");
                    } else {
                        ui_render_error("Failed to change priority");
                    }
                    break;
                case CMD_KILL_PROCESS:
                    if (scheduler_kill_process(pid) == 0) {
                        ui_render_status("Process killed successfully");
                    } else {
                        ui_render_error("Failed to kill process");
                    }
                    break;
                case CMD_SPAWN_CPU_STRESS:
                    scheduler_spawn_stress_test(0);
                    ui_render_status("CPU stress test spawned");
                    break;
                case CMD_SPAWN_MEM_STRESS:
                    scheduler_spawn_stress_test(1);
                    ui_render_status("Memory stress test spawned");
                    break;
            }
        }
        utils_msleep(100);
    }
    return NULL;
}

int pulse_init(void) {
    if (sync_init() != 0) {
        utils_error("Failed to initialize synchronization");
        return -1;
    }
    if (input_init() != 0) {
        utils_error("Failed to initialize input");
        return -1;
    }
    ui_init();
    process_table_init(&g_process_table);
    signal(SIGINT, signal_handler);
    signal(SIGTERM, signal_handler);
    signal(SIGCHLD, child_signal_handler);
    return 0;
}

void pulse_cleanup(void) {
    input_cleanup();
    ui_cleanup();
    sync_cleanup();
}

int main(void) {
    printf("%s v%s\n", PULSE_NAME, PULSE_VERSION);
    printf("Initializing...\n");
    
    if (pulse_init() != 0) {
        fprintf(stderr, "Initialization failed\n");
        return 1;
    }
    
    if (pthread_create(&scanner_thread, NULL, scanner_thread_func, NULL) != 0) {
        utils_error("Failed to create scanner thread");
        pulse_cleanup();
        return 1;
    }
    
    if (pthread_create(&ui_thread, NULL, ui_thread_func, NULL) != 0) {
        utils_error("Failed to create UI thread");
        g_running = 0;
        pthread_join(scanner_thread, NULL);
        pulse_cleanup();
        return 1;
    }
    
    if (pthread_create(&control_thread, NULL, control_thread_func, NULL) != 0) {
        utils_error("Failed to create control thread");
        g_running = 0;
        pthread_join(scanner_thread, NULL);
        pthread_join(ui_thread, NULL);
        pulse_cleanup();
        return 1;
    }
    
    while (g_running) {
        command_t cmd = input_get_command();
        switch (cmd) {
            case CMD_QUIT:
                g_running = 0;
                break;
            case CMD_CHANGE_PRIORITY: {
                g_input_mode = 1;
                pid_t pid = input_get_pid();
                if (pid > 0) {
                    int priority = input_get_priority();
                    sync_queue_command(CMD_CHANGE_PRIORITY, pid, priority);
                }
                g_input_mode = 0;
                break;
            }
            case CMD_KILL_PROCESS: {
                g_input_mode = 1;
                pid_t pid = input_get_pid();
                if (pid > 0) {
                    sync_queue_command(CMD_KILL_PROCESS, pid, 0);
                }
                g_input_mode = 0;
                break;
            }
            case CMD_SPAWN_CPU_STRESS:
                sync_queue_command(CMD_SPAWN_CPU_STRESS, 0, 0);
                break;
            case CMD_SPAWN_MEM_STRESS:
                sync_queue_command(CMD_SPAWN_MEM_STRESS, 0, 0);
                break;
            default:
                break;
        }
        utils_msleep(50);
    }
    
    pthread_join(scanner_thread, NULL);
    pthread_join(ui_thread, NULL);
    pthread_join(control_thread, NULL);
    pulse_cleanup();
    printf("\nPulse terminated cleanly.\n");
    return 0;
}
