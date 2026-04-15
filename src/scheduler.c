// ============= src/scheduler.c =============
#include "pulse.h"
#include "scheduler.h"
#include "utils.h"
#include <time.h>
#include <sys/resource.h>
#include <sched.h>

int scheduler_set_priority(pid_t pid, int priority) {
    if (priority < -20) priority = -20;
    if (priority > 19) priority = 19;
    if (setpriority(PRIO_PROCESS, pid, priority) == -1) {
        utils_error("setpriority failed for PID %d: %s", pid, strerror(errno));
        return -1;
    }
    return 0;
}

int scheduler_get_priority(pid_t pid) {
    errno = 0;
    int priority = getpriority(PRIO_PROCESS, pid);
    if (priority == -1 && errno != 0) {
        utils_error("getpriority failed for PID %d: %s", pid, strerror(errno));
        return 0;
    }
    return priority;
}

int scheduler_set_policy(pid_t pid, int policy) {
    struct sched_param param;
    int sched_policy;
    switch (policy) {
        case SCHED_POLICY_OTHER:
            sched_policy = SCHED_OTHER;
            param.sched_priority = 0;
            break;
        case SCHED_POLICY_FIFO:
            sched_policy = SCHED_FIFO;
            param.sched_priority = 1;
            break;
        case SCHED_POLICY_RR:
            sched_policy = SCHED_RR;
            param.sched_priority = 1;
            break;
        default:
            return -1;
    }
    if (sched_setscheduler(pid, sched_policy, &param) == -1) {
        utils_error("sched_setscheduler failed for PID %d: %s", pid, strerror(errno));
        return -1;
    }
    return 0;
}

int scheduler_kill_process(pid_t pid) {
    if (pid <= 1 || pid == getpid()) {
        utils_error("Cannot kill PID %d", pid);
        return -1;
    }
    if (kill(pid, SIGTERM) == -1) {
        utils_error("kill failed for PID %d: %s", pid, strerror(errno));
        return -1;
    }
    return 0;
}

pid_t scheduler_spawn_stress_test(int type) {
    pid_t pid = fork();
    if (pid == -1) {
        utils_error("fork failed: %s", strerror(errno));
        return -1;
    }
    if (pid == 0) {
        if (type == 0) {
            // Run for 30 seconds
            time_t start_time = time(NULL);
            while (time(NULL) - start_time < 30) {
                // Busy loop
            }
        } else {
            size_t alloc_size = 10 * 1024 * 1024;
            char *mem = malloc(alloc_size);
            if (mem) {
                for (size_t i = 0; i < alloc_size; i += 4096) {
                    mem[i] = 1;
                }
                sleep(60);
                free(mem);
            }
            exit(0);
        }
        exit(0);
    }
    return pid;
}
