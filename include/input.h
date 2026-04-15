// ============= include/input.h =============
#ifndef INPUT_H
#define INPUT_H

#include <sys/types.h>

typedef enum {
    CMD_NONE,
    CMD_QUIT,
    CMD_CHANGE_PRIORITY,
    CMD_KILL_PROCESS,
    CMD_SPAWN_CPU_STRESS,
    CMD_SPAWN_MEM_STRESS,
    CMD_HELP,
    CMD_REFRESH
} command_t;

int input_init(void);
void input_cleanup(void);
command_t input_get_command(void);
pid_t input_get_pid(void);
int input_get_priority(void);

#endif
