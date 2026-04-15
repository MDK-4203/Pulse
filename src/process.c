// ============= src/process.c =============
#include "pulse.h"
#include "process.h"

void process_table_init(process_table_t *table) {
    if (!table) return;
    memset(table, 0, sizeof(process_table_t));
    table->count = 0;
    table->total_cpu_time = 0;
}

void process_table_clear(process_table_t *table) {
    if (!table) return;
    for (int i = 0; i < table->count; i++) {
        table->processes[i].valid = false;
    }
    table->count = 0;
}

int process_table_update(process_table_t *table) {
    if (!table) return -1;
    for (int i = 0; i < table->count; i++) {
        table->processes[i].valid = false;
    }
    return 0;
}

process_info_t* process_table_find(process_table_t *table, pid_t pid) {
    if (!table) return NULL;
    for (int i = 0; i < table->count; i++) {
        if (table->processes[i].pid == pid && table->processes[i].valid) {
            return &table->processes[i];
        }
    }
    return NULL;
}

const char* process_state_string(process_state_t state) {
    switch (state) {
        case PROC_RUNNING:  return "RUN";
        case PROC_SLEEPING: return "SLEEP";
        case PROC_STOPPED:  return "STOP";
        case PROC_ZOMBIE:   return "ZOMBIE";
        case PROC_DEAD:     return "DEAD";
        default:            return "UNKNOWN";
    }
}
