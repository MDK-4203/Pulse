// ============= include/sync.h =============
#ifndef SYNC_H
#define SYNC_H

#include <pthread.h>

extern pthread_rwlock_t g_process_table_lock;
extern pthread_mutex_t g_command_mutex;
extern pthread_cond_t g_command_cond;

typedef struct {
    int command_pending;
    int command_type;
    pid_t target_pid;
    int param;
} command_queue_t;

extern command_queue_t g_command_queue;

int sync_init(void);
void sync_cleanup(void);
void sync_rdlock_process_table(void);
void sync_wrlock_process_table(void);
void sync_unlock_process_table(void);
void sync_queue_command(int cmd_type, pid_t pid, int param);
int sync_get_command(int *cmd_type, pid_t *pid, int *param);

#endif
