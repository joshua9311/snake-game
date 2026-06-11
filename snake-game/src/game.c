/**
 * game.c — Core game logic
 *
 * Handles snake movement, food spawning, collision detection,
 * score tracking, and difficulty-based speed scaling.
 */

#include "../include/snake.h"

/* ─── Internal Helpers ───────────────────────────────────────────────────── */

/** is_on_snake – Return 1 if point p overlaps any segment of the snake. */
static int is_on_snake(const Snake *s, Point p) {
    for (int i = 0; i < s->length; i++) {
        if (s->body[i].x == p.x && s->body[i].y == p.y) return 1;
    }
    return 0;
}

/* ─── Public API ─────────────────────────────────────────────────────────── */

/**
 * game_init – Reset the game to a fresh state.
 *
 * The snake starts in the centre of the board, three segments long,
 * heading right. A piece of food is spawned immediately.
 */
void game_init(GameState *gs, Difficulty diff) {
    memset(gs, 0, sizeof(GameState));

    gs->difficulty    = diff;
    gs->frame_delay_us = difficulty_delay(diff);
    gs->running       = 1;
    gs->paused        = 0;
    gs->high_score    = highscore_load();

    /* Place snake in the middle, 3 segments long, moving right */
    int cx = BOARD_WIDTH  / 2;
    int cy = BOARD_HEIGHT / 2;

    gs->snake.length = 3;
    gs->snake.dir    = DIR_RIGHT;
    gs->snake.grow_pending = 0;

    for (int i = 0; i < gs->snake.length; i++) {
        gs->snake.body[i].x = cx - i;
        gs->snake.body[i].y = cy;
    }

    game_spawn_food(gs);
}

/**
 * game_spawn_food – Place food at a random empty cell.
 * Retries until the chosen position is not occupied by the snake.
 */
void game_spawn_food(GameState *gs) {
    Point p;
    do {
        p.x = rand_range(1, BOARD_WIDTH  - 2);
        p.y = rand_range(1, BOARD_HEIGHT - 2);
    } while (is_on_snake(&gs->snake, p));
    gs->food = p;
}

/**
 * game_handle_input – Map a raw keypress to a direction change.
 *
 * Arrow keys are represented as two-character sequences on UNIX
 * (ESC + '[' + direction letter). WASD is also supported.
 * Prevents the snake reversing direction directly.
 * 'p' / 'P' toggles pause; 'q' / 'Q' quits.
 */
void game_handle_input(GameState *gs, char key) {
    Direction d = gs->snake.dir;

    switch (key) {
        /* Arrow key — ESC sequence: first byte was ESC, read two more */
        case '\033': {
            char seq[2] = {term_getch(), term_getch()};
            if (seq[0] == '[') {
                switch (seq[1]) {
                    case 'A': d = DIR_UP;    break;
                    case 'B': d = DIR_DOWN;  break;
                    case 'C': d = DIR_RIGHT; break;
                    case 'D': d = DIR_LEFT;  break;
                }
            }
            break;
        }
        case 'w': case 'W': d = DIR_UP;    break;
        case 's': case 'S': d = DIR_DOWN;  break;
        case 'a': case 'A': d = DIR_LEFT;  break;
        case 'd': case 'D': d = DIR_RIGHT; break;

        case 'p': case 'P':
            gs->paused = !gs->paused;
            return;

        case 'q': case 'Q':
            gs->running = 0;
            return;
    }

    /* Prevent 180° reversal */
    if ((d == DIR_UP    && gs->snake.dir == DIR_DOWN)  ||
        (d == DIR_DOWN  && gs->snake.dir == DIR_UP)    ||
        (d == DIR_LEFT  && gs->snake.dir == DIR_RIGHT) ||
        (d == DIR_RIGHT && gs->snake.dir == DIR_LEFT)) {
        return; /* ignore the input */
    }

    gs->snake.dir = d;
}

/**
 * game_update – Advance the game by one tick.
 *
 * Steps:
 *   1. Compute new head position from current direction.
 *   2. Check wall and self-collision → game over if hit.
 *   3. Check food collision → grow snake, update score.
 *   4. Shift body segments: head first, then cascade.
 *   5. Shrink tail unless grow_pending > 0.
 */
void game_update(GameState *gs) {
    if (!gs->running || gs->paused) return;

    Snake *s  = &gs->snake;
    Point  head = s->body[0];

    /* Compute candidate new head */
    switch (s->dir) {
        case DIR_UP:    head.y--; break;
        case DIR_DOWN:  head.y++; break;
        case DIR_LEFT:  head.x--; break;
        case DIR_RIGHT: head.x++; break;
        default: break;
    }

    /* Wall collision */
    if (head.x <= 0 || head.x >= BOARD_WIDTH  - 1 ||
        head.y <= 0 || head.y >= BOARD_HEIGHT - 1) {
        gs->running = 0;
        return;
    }

    /* Self collision (skip the last segment — it's about to move) */
    for (int i = 0; i < s->length - 1; i++) {
        if (s->body[i].x == head.x && s->body[i].y == head.y) {
            gs->running = 0;
            return;
        }
    }

    /* Food collision */
    int ate = (head.x == gs->food.x && head.y == gs->food.y);

    /* Shift body toward tail to make room for new head */
    int new_len = s->length + (ate ? 1 : (s->grow_pending > 0 ? 1 : 0));
    if (new_len > s->length) {
        /* extend — no tail removal needed */
        for (int i = s->length; i > 0; i--) {
            s->body[i] = s->body[i - 1];
        }
        s->length = new_len;
        if (!ate && s->grow_pending > 0) s->grow_pending--;
    } else {
        /* normal move — shift and drop tail */
        for (int i = s->length - 1; i > 0; i--) {
            s->body[i] = s->body[i - 1];
        }
    }

    s->body[0] = head;

    if (ate) {
        gs->score       += SCORE_PER_FOOD;
        s->grow_pending += GROWTH_PER_FOOD - 1; /* one segment already added */
        game_spawn_food(gs);

        /* Update high score in-game */
        if (gs->score > gs->high_score) {
            gs->high_score = gs->score;
        }

        /* Speed up slightly on higher difficulties after every 5 food */
        if (gs->difficulty >= MEDIUM) {
            int eaten = gs->score / SCORE_PER_FOOD;
            if (eaten % 5 == 0 && gs->frame_delay_us > 20000) {
                gs->frame_delay_us -= 2000;
            }
        }
    }
}

/**
 * game_check_collision – Convenience wrapper used by the main loop
 * to decide whether the game just ended.  Returns 1 if running, 0 if not.
 */
int game_check_collision(const GameState *gs) {
    return !gs->running;
}
