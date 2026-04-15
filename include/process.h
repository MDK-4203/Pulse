// ============= include/process.h =============
#ifndef PROCESS_H
#define PROCESS_H

#include <sys/types.h>
#include <stdbool.h>

typedef enum {
    PROC_RUNNING,
    PROC_SLEEPING,
    PROC_STOPPED,
    PROC_ZOMBIE,
    PROC_DEAD,
    PROC_UNKNOWN
} process_state_t;

typedef struct {
    pid_t pid;
    char name[256];
    char state;
    process_state_t state_enum;
    double cpu_percent;
    unsigned long mem_rss_kb;
    unsigned long mem_vsize_kb;
    int priority;
    unsigned long minflt;
    unsigned long majflt;
    long utime;
    long stime;
    unsigned long prev_total_time;
    bool valid;
} process_info_t;

typedef struct {
    process_info_t processes[MAX_PROCESSES];
    int count;
    unsigned long total_cpu_time;
} process_table_t;

void process_table_init(process_table_t *table);
void process_table_clear(process_table_t *table);
int process_table_update(process_table_t *table);
process_info_t* process_table_find(process_table_t *table, pid_t pid);
const char* process_state_string(process_state_t state);

#endif
