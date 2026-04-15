// ============= src/sync.c =============
#include "pulse.h"
#include "sync.h"
#include "utils.h"

pthread_rwlock_t g_process_table_lock;
pthread_mutex_t g_command_mutex;
pthread_cond_t g_command_cond;
command_queue_t g_command_queue = {0};

int sync_init(void) {
    if (pthread_rwlock_init(&g_process_table_lock, NULL) != 0) {
        utils_error("Failed to initialize process table rwlock");
        return -1;
    }
    if (pthread_mutex_init(&g_command_mutex, NULL) != 0) {
        pthread_rwlock_destroy(&g_process_table_lock);
        utils_error("Failed to initialize command mutex");
        return -1;
    }
    if (pthread_cond_init(&g_command_cond, NULL) != 0) {
        pthread_rwlock_destroy(&g_process_table_lock);
        pthread_mutex_destroy(&g_command_mutex);
        utils_error("Failed to initialize command condition variable");
        return -1;
    }
    return 0;
}

void sync_cleanup(void) {
    pthread_cond_destroy(&g_command_cond);
    pthread_mutex_destroy(&g_command_mutex);
    pthread_rwlock_destroy(&g_process_table_lock);
}

void sync_rdlock_process_table(void) {
    pthread_rwlock_rdlock(&g_process_table_lock);
}

void sync_wrlock_process_table(void) {
    pthread_rwlock_wrlock(&g_process_table_lock);
}

void sync_unlock_process_table(void) {
    pthread_rwlock_unlock(&g_process_table_lock);
}

void sync_queue_command(int cmd_type, pid_t pid, int param) {
    pthread_mutex_lock(&g_command_mutex);
    g_command_queue.command_pending = 1;
    g_command_queue.command_type = cmd_type;
    g_command_queue.target_pid = pid;
    g_command_queue.param = param;
    pthread_cond_signal(&g_command_cond);
    pthread_mutex_unlock(&g_command_mutex);
}

int sync_get_command(int *cmd_type, pid_t *pid, int *param) {
    int result = -1;
    pthread_mutex_lock(&g_command_mutex);
    if (g_command_queue.command_pending) {
        *cmd_type = g_command_queue.command_type;
        *pid = g_command_queue.target_pid;
        *param = g_command_queue.param;
        g_command_queue.command_pending = 0;
        result = 0;
    }
    pthread_mutex_unlock(&g_command_mutex);
    return result;
}
