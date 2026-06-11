/**
 * render.c — Terminal rendering
 *
 * All drawing goes through a back-buffer (char grid) that is compared
 * with the previously rendered frame.  Only changed cells are written
 * to stdout, which eliminates flicker without requiring ncurses.
 */

#include "../include/snake.h"

/* ─── Back-Buffer ────────────────────────────────────────────────────────── */

/* Two full-board grids: current and previous render pass */
static char curr_buf[BOARD_HEIGHT][BOARD_WIDTH + 1];
static char prev_buf[BOARD_HEIGHT][BOARD_WIDTH + 1];
static int  first_render = 1;

/** buf_clear – Fill the current buffer with spaces. */
static void buf_clear(void) {
    for (int y = 0; y < BOARD_HEIGHT; y++) {
        memset(curr_buf[y], SYM_EMPTY, BOARD_WIDTH);
        curr_buf[y][BOARD_WIDTH] = '\0';
    }
}

/** buf_set – Write character c at (col, row) in the current buffer. */
static void buf_set(int col, int row, char c) {
    if (col < 0 || col >= BOARD_WIDTH || row < 0 || row >= BOARD_HEIGHT) return;
    curr_buf[row][col] = c;
}

/**
 * buf_flush – Push only the cells that changed since the last flush
 * to stdout.  On the very first call every cell is written.
 */
static void buf_flush(void) {
    for (int y = 0; y < BOARD_HEIGHT; y++) {
        for (int x = 0; x < BOARD_WIDTH; x++) {
            if (first_render || curr_buf[y][x] != prev_buf[y][x]) {
                term_move_cursor(y + 1, x + 1);
                putchar(curr_buf[y][x]);
            }
        }
    }
    memcpy(prev_buf, curr_buf, sizeof(curr_buf));
    first_render = 0;
    fflush(stdout);
}

/* ─── Drawing Primitives ─────────────────────────────────────────────────── */

/** draw_border – Draw the rectangular play-field border. */
static void draw_border(void) {
    /* Top and bottom walls */
    for (int x = 0; x < BOARD_WIDTH; x++) {
        buf_set(x, 0,               SYM_WALL_H);
        buf_set(x, BOARD_HEIGHT - 1, SYM_WALL_H);
    }
    /* Left and right walls */
    for (int y = 1; y < BOARD_HEIGHT - 1; y++) {
        buf_set(0,               y, SYM_WALL_V);
        buf_set(BOARD_WIDTH - 1, y, SYM_WALL_V);
    }
    /* Corners */
    buf_set(0,               0,               SYM_CORNER);
    buf_set(BOARD_WIDTH - 1, 0,               SYM_CORNER);
    buf_set(0,               BOARD_HEIGHT - 1, SYM_CORNER);
    buf_set(BOARD_WIDTH - 1, BOARD_HEIGHT - 1, SYM_CORNER);
}

/** draw_snake – Render head and body segments into the buffer. */
static void draw_snake(const Snake *s) {
    for (int i = 0; i < s->length; i++) {
        char sym = (i == 0) ? SYM_HEAD : SYM_BODY;
        buf_set(s->body[i].x, s->body[i].y, sym);
    }
}

/** draw_food – Render the food symbol. */
static void draw_food(Point food) {
    buf_set(food.x, food.y, SYM_FOOD);
}

/**
 * draw_hud – Write the score / high-score / difficulty / controls
 * below the board (outside the buffer area) using direct cursor moves.
 *
 * We write a fixed-width line so leftover characters from longer
 * previous values are always overwritten.
 */
static void draw_hud(const GameState *gs) {
    int hud_row = BOARD_HEIGHT + 1;  /* 1-based row just below the board */

    term_move_cursor(hud_row,     1);
    printf(" Score: %-6d  High Score: %-6d  [%s]",
           gs->score, gs->high_score, difficulty_name(gs->difficulty));

    term_move_cursor(hud_row + 1, 1);
    printf(" WASD / Arrows: move   P: pause   Q: quit          ");

    fflush(stdout);
}

/* ─── Public Render Functions ────────────────────────────────────────────── */

/**
 * render_frame – Compose one complete frame and push only the delta
 * to the terminal.  Call once per game tick.
 */
void render_frame(const GameState *gs) {
    buf_clear();
    draw_border();
    draw_food(gs->food);
    draw_snake(&gs->snake);
    buf_flush();
    draw_hud(gs);
}

/**
 * render_welcome – Print the ASCII title card shown before the game starts.
 * This is a full-screen clear; back-buffer is reset afterward.
 */
void render_welcome(void) {
    term_clear();
    term_move_cursor(2, 5);
    puts("  ___  _  _   __   _  _  ____     ___   __   _  _  ____");
    term_move_cursor(3, 5);
    puts(" / __)( \\( ) / _\\ ( )/ (  __)   / __) / _\\ ( \\/ )(  __)");
    term_move_cursor(4, 5);
    puts(" \\__ \\ )  ( /    \\ )  (  ) _)   \\__ \\/    \\ )  /  ) _) ");
    term_move_cursor(5, 5);
    puts(" (___/(_)\\_)\\_/\\_/(_)\\_)(____)   (___/\\_/\\_/(__/  (____)");

    term_move_cursor(7, 5);
    puts(" A classic Snake game — built in C");
    term_move_cursor(8, 5);
    printf(" Board: %d x %d   |   JoshTech Technologies\n",
           BOARD_WIDTH, BOARD_HEIGHT);

    /* Reset back-buffer so the next render_frame is treated as first */
    first_render = 1;
    memset(prev_buf, 0, sizeof(prev_buf));
}

/**
 * render_pause – Overlay a PAUSED banner at the centre of the board.
 * Does not use the back-buffer — just writes directly.
 */
void render_pause(void) {
    int mid_y = BOARD_HEIGHT / 2;
    int mid_x = BOARD_WIDTH  / 2 - 5;
    term_move_cursor(mid_y,     mid_x);
    printf("[ PAUSED ]");
    term_move_cursor(mid_y + 1, mid_x);
    printf("Press P to resume");
    fflush(stdout);
}

/**
 * render_game_over – Display the end screen with the final score,
 * new-high-score announcement if applicable, and replay prompt.
 */
void render_game_over(const GameState *gs) {
    term_clear();
    int new_high = (gs->score > 0 && gs->score == gs->high_score);

    term_move_cursor(3, 5);
    puts("  ____   __   _  _  ____     __  _  _  ____  ____ ");
    term_move_cursor(4, 5);
    puts(" / ___) / _\\ ( \\/ )(  __)   /  \\( \\/ )(  __)(  _ \\");
    term_move_cursor(5, 5);
    puts(" \\___ \\/    \\ )  /  ) _)   (  O ))  /  ) _)  )   /");
    term_move_cursor(6, 5);
    puts(" (____/\\_/\\_/(__/  (____)   \\__/(__/  (____)(__\\_)");

    term_move_cursor(9, 5);
    printf(" Final Score  : %d\n", gs->score);
    term_move_cursor(10, 5);
    printf(" High Score   : %d\n", gs->high_score);
    term_move_cursor(11, 5);
    printf(" Snake Length : %d segments\n", gs->snake.length);
    term_move_cursor(12, 5);
    printf(" Difficulty   : %s\n", difficulty_name(gs->difficulty));

    if (new_high) {
        term_move_cursor(14, 5);
        printf(" ★  NEW HIGH SCORE!  ★\n");
    }

    term_move_cursor(16, 5);
    printf(" Play again? [Y / N] : ");
    fflush(stdout);
}
