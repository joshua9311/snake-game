/**
 * snake.h — Core types, constants, and function declarations
 * Snake Game in C  |  JoshTech Technologies
 */

#ifndef SNAKE_H
#define SNAKE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* ─── Platform Detection ─────────────────────────────────────────────────── */
#ifdef _WIN32
  #define PLATFORM_WINDOWS
  #include <windows.h>
  #include <conio.h>
#else
  #define PLATFORM_UNIX
  /* _POSIX_C_SOURCE ≥ 200112L gives us usleep, useconds_t, and POSIX select */
  #define _POSIX_C_SOURCE 200112L
  #include <unistd.h>
  #include <termios.h>
  #include <sys/select.h>
  #include <sys/ioctl.h>
#endif

/* ─── Game Dimensions ────────────────────────────────────────────────────── */
#define BOARD_WIDTH     40
#define BOARD_HEIGHT    20
#define MAX_SNAKE_LEN   (BOARD_WIDTH * BOARD_HEIGHT)

/* ─── Difficulty Settings ────────────────────────────────────────────────── */
#define DIFF_EASY       200000   /* microseconds between frames */
#define DIFF_MEDIUM     120000
#define DIFF_HARD       70000
#define DIFF_INSANE     35000

/* ─── File Paths ─────────────────────────────────────────────────────────── */
#define HIGHSCORE_FILE  ".snake_highscore"

/* ─── Symbols ────────────────────────────────────────────────────────────── */
#define SYM_HEAD        '@'
#define SYM_BODY        'O'
#define SYM_FOOD        '*'
#define SYM_WALL_H      '-'
#define SYM_WALL_V      '|'
#define SYM_CORNER      '+'
#define SYM_EMPTY       ' '

/* ─── Score & Growth ─────────────────────────────────────────────────────── */
#define SCORE_PER_FOOD  10
#define GROWTH_PER_FOOD  3

/* ─── Direction Enum ─────────────────────────────────────────────────────── */
typedef enum {
    DIR_UP    = 0,
    DIR_DOWN  = 1,
    DIR_LEFT  = 2,
    DIR_RIGHT = 3,
    DIR_NONE  = 4
} Direction;

/* ─── Difficulty Enum ────────────────────────────────────────────────────── */
typedef enum {
    EASY   = 0,
    MEDIUM = 1,
    HARD   = 2,
    INSANE = 3
} Difficulty;

/* ─── Point ──────────────────────────────────────────────────────────────── */
typedef struct {
    int x;
    int y;
} Point;

/* ─── Snake ──────────────────────────────────────────────────────────────── */
typedef struct {
    Point     body[MAX_SNAKE_LEN]; /* body[0] = head */
    int       length;
    Direction dir;
    int       grow_pending;        /* segments to grow before tail shrinks */
} Snake;

/* ─── Game State ─────────────────────────────────────────────────────────── */
typedef struct {
    Snake      snake;
    Point      food;
    int        score;
    int        high_score;
    int        running;           /* 1 = in play, 0 = game over */
    int        paused;
    Difficulty difficulty;
    int        frame_delay_us;    /* frame period in microseconds */
} GameState;

/* ─── Function Declarations ──────────────────────────────────────────────── */

/* terminal.c */
void  term_init(void);
void  term_restore(void);
void  term_clear(void);
void  term_hide_cursor(void);
void  term_show_cursor(void);
void  term_move_cursor(int row, int col);
int   term_kbhit(void);
char  term_getch(void);

/* render.c */
void  render_frame(const GameState *gs);
void  render_welcome(void);
void  render_game_over(const GameState *gs);
void  render_pause(void);

/* game.c */
void  game_init(GameState *gs, Difficulty diff);
void  game_update(GameState *gs);
void  game_handle_input(GameState *gs, char key);
void  game_spawn_food(GameState *gs);
int   game_check_collision(const GameState *gs);

/* highscore.c */
int   highscore_load(void);
void  highscore_save(int score);

/* input.c */
Difficulty input_difficulty_menu(void);
int        input_play_again(void);

/* utils.c */
void  sleep_us(int microseconds);
int   rand_range(int min, int max);
const char *difficulty_name(Difficulty d);
int   difficulty_delay(Difficulty d);

#endif /* SNAKE_H */
