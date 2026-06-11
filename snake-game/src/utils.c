/**
 * utils.c — Miscellaneous helpers
 *
 * Cross-platform sleep, bounded random number generation,
 * and difficulty metadata accessors.
 */

/* Needed for usleep / useconds_t on strict POSIX systems */
#define _POSIX_C_SOURCE 200112L

#include "../include/snake.h"

/**
 * sleep_us – Sleep for approximately `microseconds` microseconds.
 * Uses nanosleep() on POSIX (avoids usleep deprecation warning),
 * and Sleep() on Windows (millisecond granularity).
 */
void sleep_us(int microseconds) {
#ifdef PLATFORM_UNIX
    struct timespec ts;
    ts.tv_sec  = microseconds / 1000000;
    ts.tv_nsec = (long)(microseconds % 1000000) * 1000L;
    nanosleep(&ts, NULL);
#else
    Sleep((DWORD)(microseconds / 1000));
#endif
}

/**
 * rand_range – Return a pseudo-random integer in [min, max] (inclusive).
 * Assumes srand() has already been seeded.
 */
int rand_range(int min, int max) {
    if (max <= min) return min;
    return min + rand() % (max - min + 1);
}

/**
 * difficulty_name – Human-readable label for a difficulty level.
 */
const char *difficulty_name(Difficulty d) {
    switch (d) {
        case EASY:   return "Easy";
        case MEDIUM: return "Medium";
        case HARD:   return "Hard";
        case INSANE: return "Insane";
        default:     return "Unknown";
    }
}

/**
 * difficulty_delay – Frame period in microseconds for a difficulty level.
 * Lower values = faster snake.
 */
int difficulty_delay(Difficulty d) {
    switch (d) {
        case EASY:   return DIFF_EASY;
        case MEDIUM: return DIFF_MEDIUM;
        case HARD:   return DIFF_HARD;
        case INSANE: return DIFF_INSANE;
        default:     return DIFF_MEDIUM;
    }
}
