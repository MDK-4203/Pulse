// ============= src/procfs.c =============
#include "pulse.h"
#include "procfs.h"
#include "utils.h"
#include <dirent.h>
#include <ctype.h>
#include <sys/stat.h>

int procfs_read_process(pid_t pid, process_info_t *info) {
    char path[256];
    FILE *fp;
    char state;
    int priority;
    unsigned long utime, stime, vsize, rss;
    unsigned long minflt, majflt;
    char comm[256];
    int ret;
    
    if (!info) return -1;
    
    snprintf(path, sizeof(path), "/proc/%d/stat", pid);
    fp = fopen(path, "r");
    if (!fp) return -1;
    
    ret = fscanf(fp, "%*d (%255[^)]) %c %*d %*d %*d %*d %*d %*u %lu %*u %lu %*u %lu %lu %*d %*d %d",
                 comm, &state, &minflt, &majflt, &utime, &stime, &priority);
    
    if (ret < 7) {
        fclose(fp);
        return -1;
    }
    fclose(fp);
    
    snprintf(path, sizeof(path), "/proc/%d/statm", pid);
    fp = fopen(path, "r");
    if (fp) {
        if (fscanf(fp, "%lu %lu", &vsize, &rss) == 2) {
            info->mem_vsize_kb = (vsize * sysconf(_SC_PAGESIZE)) / 1024;
            info->mem_rss_kb = (rss * sysconf(_SC_PAGESIZE)) / 1024;
        }
        fclose(fp);
    }
    
    info->pid = pid;
    utils_safe_strncpy(info->name, comm, sizeof(info->name));
    info->state = state;
    info->priority = priority;
    info->utime = utime;
    info->stime = stime;
    info->minflt = minflt;
    info->majflt = majflt;
    info->valid = true;
    
    switch (state) {
        case 'R': info->state_enum = PROC_RUNNING; break;
        case 'S': info->state_enum = PROC_SLEEPING; break;
        case 'T': info->state_enum = PROC_STOPPED; break;
        case 'Z': info->state_enum = PROC_ZOMBIE; break;
        case 'X': info->state_enum = PROC_DEAD; break;
        default:  info->state_enum = PROC_UNKNOWN; break;
    }
    
    // CPU percent is calculated in procfs_scan_processes using deltas
    info->cpu_percent = 0.0;
    
    return 0;
}

int procfs_scan_processes(process_table_t *table) {
    DIR *dir;
    struct dirent *entry;
    pid_t pid;
    int count = 0;
    static process_table_t old_table;
    static int first_run = 1;
    
    if (!table) return -1;
    
    if (first_run) {
        memset(&old_table, 0, sizeof(process_table_t));
        first_run = 0;
    } else {
        memcpy(&old_table, table, sizeof(process_table_t));
    }
    
    dir = opendir("/proc");
    if (!dir) return -1;
    
    process_table_clear(table);
    
    while ((entry = readdir(dir)) != NULL && count < MAX_PROCESSES) {
        if (!isdigit(entry->d_name[0])) continue;
        pid = atoi(entry->d_name);
        if (pid <= 0) continue;
        
        process_info_t *info = &table->processes[count];
        if (procfs_read_process(pid, info) == 0) {
            // Find in old table to calculate CPU delta
            process_info_t *old_info = process_table_find(&old_table, pid);
            if (old_info) {
                unsigned long total_now = info->utime + info->stime;
                unsigned long total_old = old_info->utime + old_info->stime;
                if (total_now >= total_old) {
                    unsigned long delta = total_now - total_old;
                    // Simplified: delta is in clock ticks. 
                    // REFRESH_INTERVAL_MS is 1000ms.
                    // Assuming 100 ticks per second (common).
                    info->cpu_percent = (double)delta; 
                } else {
                    info->cpu_percent = 0.0;
                }
            } else {
                info->cpu_percent = 0.0;
            }
            count++;
        }
    }
    
    closedir(dir);
    table->count = count;
    return count;
}

unsigned long procfs_get_system_uptime(void) {
    FILE *fp;
    double uptime;
    fp = fopen("/proc/uptime", "r");
    if (!fp) return 0;
    if (fscanf(fp, "%lf", &uptime) != 1) {
        fclose(fp);
        return 0;
    }
    fclose(fp);
    return (unsigned long)uptime;
}

int procfs_get_cpu_count(void) {
    FILE *fp;
    char line[256];
    int count = 0;
    fp = fopen("/proc/cpuinfo", "r");
    if (!fp) return 1;
    while (fgets(line, sizeof(line), fp)) {
        if (strncmp(line, "processor", 9) == 0) count++;
    }
    fclose(fp);
    return count > 0 ? count : 1;
}
