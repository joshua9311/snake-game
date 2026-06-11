/**
 * terminal.c — Cross-platform terminal control
 *
 * Handles raw-mode input, cursor movement, and screen clearing
 * for both UNIX (termios) and Windows (conio / Win32 Console API).
 */

#include "../include/snake.h"

/* ─── UNIX Implementation ────────────────────────────────────────────────── */
#ifdef PLATFORM_UNIX

static struct termios g_orig_termios;  /* saved terminal state for restore */

/**
 * term_init – Switch the terminal into raw (non-canonical, no-echo) mode.
 * Registers term_restore() via atexit() so the shell is always cleaned up.
 */
void term_init(void) {
    struct termios raw;
    tcgetattr(STDIN_FILENO, &g_orig_termios);
    atexit(term_restore);

    raw = g_orig_termios;
    raw.c_lflag &= ~(ECHO | ICANON); /* disable echo & line buffering */
    raw.c_cc[VMIN]  = 0;             /* non-blocking read                */
    raw.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
}

/** term_restore – Bring the terminal back to its original state. */
void term_restore(void) {
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &g_orig_termios);
    term_show_cursor();
}

/** term_clear – Clear the entire screen. */
void term_clear(void) {
    printf("\033[2J");
    fflush(stdout);
}

/** term_hide_cursor – Hide the text cursor to reduce flicker. */
void term_hide_cursor(void) {
    printf("\033[?25l");
    fflush(stdout);
}

/** term_show_cursor – Restore the text cursor. */
void term_show_cursor(void) {
    printf("\033[?25h");
    fflush(stdout);
}

/**
 * term_move_cursor – Position the cursor at (row, col).
 * Both parameters are 1-based as required by ANSI escape codes.
 */
void term_move_cursor(int row, int col) {
    printf("\033[%d;%dH", row, col);
}

/**
 * term_kbhit – Return 1 if a key is waiting in stdin, 0 otherwise.
 * Uses select() with a zero timeout for non-blocking polling.
 */
int term_kbhit(void) {
    struct timeval tv = {0, 0};
    fd_set fds;
    FD_ZERO(&fds);
    FD_SET(STDIN_FILENO, &fds);
    return select(STDIN_FILENO + 1, &fds, NULL, NULL, &tv) > 0;
}

/**
 * term_getch – Read one character from stdin without blocking.
 * Returns 0 if no character is available.
 */
char term_getch(void) {
    char c = 0;
    if (term_kbhit()) {
        ssize_t n = read(STDIN_FILENO, &c, 1);
        (void)n;  /* non-blocking poll; ignore partial-read edge case */
    }
    return c;
}

/* ─── Windows Implementation ─────────────────────────────────────────────── */
#else /* PLATFORM_WINDOWS */

static HANDLE g_hConsole;
static DWORD  g_orig_console_mode;

void term_init(void) {
    g_hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    HANDLE hIn = GetStdHandle(STD_INPUT_HANDLE);
    GetConsoleMode(hIn, &g_orig_console_mode);
    DWORD mode = g_orig_console_mode & ~(ENABLE_ECHO_INPUT | ENABLE_LINE_INPUT);
    SetConsoleMode(hIn, mode);
    atexit(term_restore);
}

void term_restore(void) {
    HANDLE hIn = GetStdHandle(STD_INPUT_HANDLE);
    SetConsoleMode(hIn, g_orig_console_mode);
    term_show_cursor();
}

void term_clear(void) {
    system("cls");
}

void term_hide_cursor(void) {
    CONSOLE_CURSOR_INFO ci = {1, FALSE};
    SetConsoleCursorInfo(g_hConsole, &ci);
}

void term_show_cursor(void) {
    CONSOLE_CURSOR_INFO ci = {1, TRUE};
    SetConsoleCursorInfo(g_hConsole, &ci);
}

void term_move_cursor(int row, int col) {
    COORD coord = {(SHORT)(col - 1), (SHORT)(row - 1)};
    SetConsoleCursorPosition(g_hConsole, coord);
}

int term_kbhit(void) {
    return _kbhit();
}

char term_getch(void) {
    if (_kbhit()) return (char)_getch();
    return 0;
}

#endif /* PLATFORM_UNIX / PLATFORM_WINDOWS */
