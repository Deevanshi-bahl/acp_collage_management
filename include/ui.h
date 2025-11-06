#ifndef UI_H
#define UI_H

/* ---------- Colors & styles (ANSI) ---------- */
#define RESET   "\x1b[0m"
#define DIM     "\x1b[2m"
#define BOLD    "\x1b[1m"

#define FG_GRAY   "\x1b[38;5;245m"
#define FG_BLUE   "\x1b[34m"
#define FG_CYAN   "\x1b[36m"
#define FG_GREEN  "\x1b[32m"
#define FG_YELLOW "\x1b[33m"
#define FG_RED    "\x1b[31m"
#define FG_MAG    "\x1b[35m"
#define FG_WHITE  "\x1b[97m"

#define BG_GRAY   "\x1b[48;5;238m"
#define BG_BLUE   "\x1b[44m"

/* ---------- Public API ---------- */
void ui_enable_ansi(void);             /* enable ANSI & UTF-8 on Windows */
void ui_clear(void);                   /* clear screen */
void ui_title(const char *title);      /* big banner */
void ui_hr(void);                      /* subtle horizontal rule */
void ui_center(const char *s, int w);  /* center a line within width */

void ui_table_header(const char *left, const char *right, int wleft, int wright);
void ui_table_row_lr(const char *left, const char *right, int wleft, int wright);

void ui_progress_bar(int width, int pct, const char *label_left, const char *label_right);
/* safe width to use for 80-col terminals */
int  ui_term_width_hint(void);

#endif
