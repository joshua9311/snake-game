/**
 * main.c — Entry point and main game loop
 *
 * Program flow:
 *   1. Initialise terminal (raw mode, hidden cursor).
 *   2. Show welcome screen and difficulty menu.
 *   3. Run the game loop until collision or quit.
 *   4. Show game-over screen, save high score.
 *   5. Ask to play again; loop back to (2) or exit.
 */

#include "../include/snake.h"

/* ─── Game Loop ──────────────────────────────────────────────────────────── */

/**
 * run_game – Execute one full game session with the given difficulty.
 *
 * The loop ticks at `frame_delay_us` microseconds per frame.
 * Input is polled non-blocking at the top of each tick so the snake
 * keeps moving even if the player holds a key.
 *
 * Returns the final score.
 */
static int run_game(Difficulty diff) {
    GameState gs;
    game_init(&gs, diff);

    term_clear();
    term_hide_cursor();

    while (gs.running) {
        /* 1. Poll keyboard */
        if (term_kbhit()) {
            char key = term_getch();
            game_handle_input(&gs, key);
        }

        /* 2. Advance game state */
        game_update(&gs);

        /* 3. Render */
        render_frame(&gs);

        /* 4. Show pause overlay if needed */
        if (gs.paused) {
            render_pause();
            /* Spin until unpaused or quit */
            while (gs.paused && gs.running) {
                if (term_kbhit()) {
                    char key = term_getch();
                    game_handle_input(&gs, key);
                }
                sleep_us(50000); /* 50 ms polling while paused */
            }
        }

        /* 5. Frame rate limiter */
        sleep_us(gs.frame_delay_us);
    }

    /* Persist high score */
    highscore_save(gs.score);

    return gs.score;
}

/* ─── Main ───────────────────────────────────────────────────────────────── */

int main(void) {
    srand((unsigned int)time(NULL));

    term_init();      /* switch to raw mode; registers atexit cleanup */
    term_hide_cursor();

    int keep_playing = 1;

    while (keep_playing) {
        /* Welcome + difficulty selection */
        render_welcome();
        Difficulty diff = input_difficulty_menu();

        /* Play */
        int score = run_game(diff);
        (void)score; /* score is already inside gs; used by render_game_over */

        /* Reconstruct gs just for the game-over screen
           (score persisted inside run_game, so reload high score) */
        GameState gs_final;
        game_init(&gs_final, diff);          /* re-init to clear state   */
        gs_final.score      = score;
        gs_final.high_score = highscore_load();
        gs_final.running    = 0;

        term_show_cursor();
        render_game_over(&gs_final);

        keep_playing = input_play_again();
    }

    term_clear();
    term_show_cursor();
    term_move_cursor(1, 1);
    printf("Thanks for playing Snake! 🐍\n");

    return 0;
}
