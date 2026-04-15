// ============= include/scheduler.h =============
#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <sys/types.h>

#define SCHED_POLICY_OTHER 0
#define SCHED_POLICY_FIFO  1
#define SCHED_POLICY_RR    2

int scheduler_set_priority(pid_t pid, int priority);
int scheduler_get_priority(pid_t pid);
int scheduler_set_policy(pid_t pid, int policy);
int scheduler_kill_process(pid_t pid);
pid_t scheduler_spawn_stress_test(int type);

#endif
