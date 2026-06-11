/**
 * highscore.c — Persistent high-score storage
 *
 * Scores are written to a plain-text file (HIGHSCORE_FILE) in the
 * user's current working directory.  The file contains a single
 * integer on the first line.
 */

#include "../include/snake.h"

/**
 * highscore_load – Read the stored high score from disk.
 * Returns 0 if the file does not exist or cannot be parsed.
 */
int highscore_load(void) {
    FILE *f = fopen(HIGHSCORE_FILE, "r");
    if (!f) return 0;

    int score = 0;
    if (fscanf(f, "%d", &score) != 1) score = 0;
    fclose(f);
    return score;
}

/**
 * highscore_save – Persist the new high score to disk.
 * Only writes when score exceeds the previously saved value.
 */
void highscore_save(int score) {
    int current = highscore_load();
    if (score <= current) return;

    FILE *f = fopen(HIGHSCORE_FILE, "w");
    if (!f) {
        /* Non-fatal: silently skip if the file cannot be created */
        return;
    }
    fprintf(f, "%d\n", score);
    fclose(f);
}
