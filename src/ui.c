#include <stdio.h>
#include <string.h>
#ifdef _WIN32
  #include <windows.h>
#endif
#include "ui.h"

/* UTF-8 bytes for box characters (avoid source-encoding issues) */
#define H_HEAVY "\xE2\x95\x90"  /* '═' */
#define H_LIGHT "\xE2\x94\x80"  /* '─' */

static void repeat_s(const char *s, int n){ for (int i=0;i<n;i++) fputs(s, stdout); }

void ui_enable_ansi(void){
#ifdef _WIN32
  HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
  if (hOut != INVALID_HANDLE_VALUE){
    DWORD mode = 0; GetConsoleMode(hOut, &mode);
    mode |= 0x0004; /* ENABLE_VIRTUAL_TERMINAL_PROCESSING */
    SetConsoleMode(hOut, mode);
  }
  SetConsoleOutputCP(65001); /* UTF-8 */
#endif
}

int ui_term_width_hint(void){ return 80; }

void ui_clear(void){ printf("\x1b[2J\x1b[H"); }

static void repeat(char ch, int n){ for(int i=0;i<n;i++) putchar(ch); } /* keep if you still want ASCII */

void ui_title(const char *title){
  int w = ui_term_width_hint();
  printf(FG_CYAN BOLD);
  repeat_s(H_HEAVY, w); printf(RESET "\n");
  ui_center(title, w);
  printf(FG_CYAN); repeat_s(H_HEAVY, w); printf(RESET "\n\n");
}

void ui_hr(void){
  int w = ui_term_width_hint();
  printf(FG_GRAY); repeat_s(H_LIGHT, w); printf(RESET "\n");
}

void ui_center(const char *s, int w){
  int len = (int)strlen(s);
  int pad = (w - len) / 2; if (pad < 0) pad = 0;
  repeat(' ', pad); printf("%s\n", s);
}

void ui_table_header(const char *left, const char *right, int wleft, int wright){
  printf(BOLD FG_WHITE "%-*s" RESET "  " DIM FG_GRAY "%*s" RESET "\n", wleft, left, wright, right);
  ui_hr();
}

void ui_table_row_lr(const char *left, const char *right, int wleft, int wright){
  printf("%-*s  %*s\n", wleft, left, wright, right);
}

void ui_progress_bar(int width, int pct, const char *label_left, const char *label_right){
  if (pct < 0) pct = 0;
  if (pct > 100) pct = 100;

  int inner = width - 2;                    /* [........] */
  if (inner < 1) inner = 1;
  int filled = inner * pct / 100;

  const char *col = FG_GREEN;
  if (pct < 34) col = FG_RED;
  else if (pct < 67) col = FG_YELLOW;

  printf("%s[", FG_GRAY);
  for (int i=0;i<inner;i++){
    if (i < filled) printf("%s█" RESET FG_GRAY, col);
    else putchar(' ');
  }
  printf("]" RESET "  ");

  if (label_left)  printf("%s%s" RESET, BOLD, label_left);
  if (label_right) printf("  " DIM "%s" RESET, label_right);
  putchar('\n');
}
