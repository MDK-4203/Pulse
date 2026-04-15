// ============= src/ui.c =============
#include "pulse.h"
#include "ui.h"
#include "utils.h"
#include <termios.h>

static struct termios orig_termios;
static char status_message[256] = "";
static char error_message[256] = "";

void ui_init(void) {
    tcgetattr(STDIN_FILENO, &orig_termios);
}

void ui_cleanup(void) {
    tcsetattr(STDIN_FILENO, TCSANOW, &orig_termios);
    ui_clear_screen();
    ui_move_cursor(0, 0);
}

void ui_clear_screen(void) {
    printf("\033[2J");
    printf("\033[H");
}

void ui_move_cursor(int row, int col) {
    printf("\033[%d;%dH", row, col);
}

void ui_render_header(void) {
    printf(COLOR_BOLD COLOR_CYAN);
    printf("╔══════════════════════════════════════════════════════════════════════════════╗\n");
    printf("║                    PULSE - Process Resource Controller                       ║\n");
    printf("╚══════════════════════════════════════════════════════════════════════════════╝\n");
    printf(COLOR_RESET);
}

void ui_render_process_table(process_table_t *table) {
    if (!table) return;
    printf("\n");
    printf(COLOR_BOLD);
    printf("%-8s %-20s %-8s %-10s %-10s %-8s %-8s %-8s\n",
           "PID", "NAME", "STATE", "CPU%", "MEM(KB)", "PRIORITY", "MINFLT", "MAJFLT");
    printf(COLOR_RESET);
    printf("─────────────────────────────────────────────────────────────────────────────────\n");
    int display_count = table->count < 15 ? table->count : 15;
    for (int i = 0; i < display_count; i++) {
        process_info_t *proc = &table->processes[i];
        if (!proc->valid) continue;
        switch (proc->state_enum) {
            case PROC_RUNNING:
                printf(COLOR_GREEN);
                break;
            case PROC_ZOMBIE:
                printf(COLOR_RED);
                break;
            case PROC_STOPPED:
                printf(COLOR_YELLOW);
                break;
            default:
                printf(COLOR_RESET);
                break;
        }
        printf("%-8d %-20s %-8s %-10.1f %-10lu %-8d %-8lu %-8lu\n",
               proc->pid, proc->name, process_state_string(proc->state_enum),
               proc->cpu_percent, proc->mem_rss_kb, proc->priority,
               proc->minflt, proc->majflt);
        printf(COLOR_RESET);
    }
    printf("\n");
    printf("Total processes: %d (showing top %d)\n", table->count, display_count);
}

void ui_render_menu(void) {
    printf("\n");
    printf(COLOR_BOLD COLOR_BLUE);
    printf("Commands:\n");
    printf(COLOR_RESET);
    printf("  [p] Change Priority    [k] Kill Process    [c] CPU Stress    [m] Mem Stress\n");
    printf("  [r] Refresh            [h] Help            [q] Quit\n");
    if (strlen(status_message) > 0) {
        printf("\n" COLOR_GREEN "Status: %s" COLOR_RESET "\n", status_message);
    }
    if (strlen(error_message) > 0) {
        printf("\n" COLOR_RED "Error: %s" COLOR_RESET "\n", error_message);
    }
}

void ui_render_error(const char *message) {
    if (message) {
        utils_safe_strncpy(error_message, message, sizeof(error_message));
        status_message[0] = '\0';
    }
}

void ui_render_status(const char *message) {
    if (message) {
        utils_safe_strncpy(status_message, message, sizeof(status_message));
        error_message[0] = '\0';
    }
}
