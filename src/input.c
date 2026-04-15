// ============= src/input.c =============
#include "pulse.h"
#include "input.h"
#include "utils.h"
#include <termios.h>
#include <fcntl.h>

static struct termios orig_termios;

int input_init(void) {
    struct termios raw;
    if (tcgetattr(STDIN_FILENO, &orig_termios) == -1) return -1;
    raw = orig_termios;
    raw.c_lflag &= ~(ECHO | ICANON);
    raw.c_cc[VMIN] = 0;
    raw.c_cc[VTIME] = 0;
    if (tcsetattr(STDIN_FILENO, TCSANOW, &raw) == -1) return -1;
    int flags = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, flags | O_NONBLOCK);
    return 0;
}

void input_cleanup(void) {
    tcsetattr(STDIN_FILENO, TCSANOW, &orig_termios);
    int flags = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, flags & ~O_NONBLOCK);
}

command_t input_get_command(void) {
    char c;
    if (read(STDIN_FILENO, &c, 1) == 1) {
        switch (c) {
            case 'q': case 'Q': return CMD_QUIT;
            case 'p': case 'P': return CMD_CHANGE_PRIORITY;
            case 'k': case 'K': return CMD_KILL_PROCESS;
            case 'c': case 'C': return CMD_SPAWN_CPU_STRESS;
            case 'm': case 'M': return CMD_SPAWN_MEM_STRESS;
            case 'r': case 'R': return CMD_REFRESH;
            case 'h': case 'H': return CMD_HELP;
            default: return CMD_NONE;
        }
    }
    return CMD_NONE;
}

pid_t input_get_pid(void) {
    struct termios raw, orig;
    char buffer[32];
    int i = 0;
    char c;
    tcgetattr(STDIN_FILENO, &orig);
    raw = orig;
    raw.c_lflag |= (ECHO | ICANON);
    tcsetattr(STDIN_FILENO, TCSANOW, &raw);
    int flags = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, flags & ~O_NONBLOCK);
    printf("\nEnter PID: ");
    fflush(stdout);
    while (i < (int)sizeof(buffer) - 1 && read(STDIN_FILENO, &c, 1) == 1) {
        if (c == '\n') break;
        buffer[i++] = c;
    }
    buffer[i] = '\0';
    tcsetattr(STDIN_FILENO, TCSANOW, &orig);
    fcntl(STDIN_FILENO, F_SETFL, flags | O_NONBLOCK);
    pid_t pid = atoi(buffer);
    return pid > 0 ? pid : -1;
}

int input_get_priority(void) {
    struct termios raw, orig;
    char buffer[32];
    int i = 0;
    char c;
    tcgetattr(STDIN_FILENO, &orig);
    raw = orig;
    raw.c_lflag |= (ECHO | ICANON);
    tcsetattr(STDIN_FILENO, TCSANOW, &raw);
    int flags = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, flags & ~O_NONBLOCK);
    printf("Enter priority (-20 to 19): ");
    fflush(stdout);
    while (i < (int)sizeof(buffer) - 1 && read(STDIN_FILENO, &c, 1) == 1) {
        if (c == '\n') break;
        buffer[i++] = c;
    }
    buffer[i] = '\0';
    tcsetattr(STDIN_FILENO, TCSANOW, &orig);
    fcntl(STDIN_FILENO, F_SETFL, flags | O_NONBLOCK);
    int priority = atoi(buffer);
    if (priority < -20) priority = -20;
    if (priority > 19) priority = 19;
    return priority;
}
