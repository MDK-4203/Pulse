#ifndef PROCFS_H
#define PROCFS_H

#include "process.h"

int procfs_read_process(pid_t pid, process_info_t *info);
int procfs_scan_processes(process_table_t *table);
unsigned long procfs_get_system_uptime(void);
int procfs_get_cpu_count(void);

#endif
