// ============= include/ui.h =============
#ifndef UI_H
#define UI_H

#include "process.h"

void ui_clear_screen(void);
void ui_move_cursor(int row, int col);
void ui_render_header(void);
void ui_render_process_table(process_table_t *table);
void ui_render_menu(void);
void ui_render_error(const char *message);
void ui_render_status(const char *message);
void ui_init(void);
void ui_cleanup(void);

#endif
