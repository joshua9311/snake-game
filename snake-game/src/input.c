/**
 * input.c — Interactive menus
 *
 * Provides the difficulty-selection screen shown at startup and the
 * "play again?" prompt shown after each game over.
 *
 * Terminal raw mode must already be active before calling these.
 */

#include "../include/snake.h"

/**
 * input_difficulty_menu – Present four difficulty choices and block
 * until the user presses a valid key.
 *
 * Returns the chosen Difficulty enum value.
 */
Difficulty input_difficulty_menu(void) {
    term_move_cursor(11, 5);
    puts(" Select Difficulty:");
    term_move_cursor(12, 7);
    printf("[1] Easy    — %d ms/frame\n", DIFF_EASY   / 1000);
    term_move_cursor(13, 7);
    printf("[2] Medium  — %d ms/frame\n", DIFF_MEDIUM / 1000);
    term_move_cursor(14, 7);
    printf("[3] Hard    — %d ms/frame\n", DIFF_HARD   / 1000);
    term_move_cursor(15, 7);
    printf("[4] Insane  — %d ms/frame\n", DIFF_INSANE / 1000);
    term_move_cursor(17, 5);
    printf(" Press 1-4 to begin: ");
    fflush(stdout);

    /* Block-read a single digit; spin until valid */
    while (1) {
        /* Temporarily switch to blocking read for the menu */
#ifdef PLATFORM_UNIX
        struct termios blk;
        tcgetattr(STDIN_FILENO, &blk);
        blk.c_cc[VMIN] = 1;
        tcsetattr(STDIN_FILENO, TCSAFLUSH, &blk);
        char c = getchar();
        /* Restore non-blocking */
        blk.c_cc[VMIN] = 0;
        tcsetattr(STDIN_FILENO, TCSAFLUSH, &blk);
#else
        char c = (char)_getch();
#endif
        switch (c) {
            case '1': return EASY;
            case '2': return MEDIUM;
            case '3': return HARD;
            case '4': return INSANE;
            default: break;
        }
    }
}

/**
 * input_play_again – Read Y/N after a game-over screen.
 * Returns 1 for yes, 0 for no.
 */
int input_play_again(void) {
    while (1) {
#ifdef PLATFORM_UNIX
        struct termios blk;
        tcgetattr(STDIN_FILENO, &blk);
        blk.c_cc[VMIN] = 1;
        tcsetattr(STDIN_FILENO, TCSAFLUSH, &blk);
        char c = getchar();
        blk.c_cc[VMIN] = 0;
        tcsetattr(STDIN_FILENO, TCSAFLUSH, &blk);
#else
        char c = (char)_getch();
#endif
        if (c == 'y' || c == 'Y') return 1;
        if (c == 'n' || c == 'N') return 0;
    }
}
