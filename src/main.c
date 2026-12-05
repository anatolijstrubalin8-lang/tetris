#include <stdlib.h>
#include <time.h>
#include "tetris.h"
#include "terminal.h"
#include "game.h"
#include "render.h"

#define TICK_MS 16
#define BASE_DROP_MS 500
#define MIN_DROP_MS 100
#define DROP_STEP_MS 40

static long timespecDiffMs(struct timespec *a, struct timespec *b) {
    long secDiff = a->tv_sec - b->tv_sec;
    long nsecDiff = a->tv_nsec - b->tv_nsec;
    return secDiff * 1000 + nsecDiff / 1000000;
}

static long getDropIntervalMs(long score) {
    long interval = BASE_DROP_MS - (score / 100) * DROP_STEP_MS;
    if (interval < MIN_DROP_MS) {
        return MIN_DROP_MS;
    }
    return interval;
}

static void handleKey(game_t *game, int key) {
    switch (key) {
        case 'a':
            tryMove(game, -1, 0, 0);
            break;
        case 'd':
            tryMove(game, 1, 0, 0);
            break;
        case 's':
            tryMove(game, 0, 1, 0);
            break;
        case 'w':
            tryMove(game, 0, 0, 1);
            break;
        case ' ':
            gameHardDrop(game);
            break;
        case 'c':
            gameHoldPiece(game);
            break;
        default:
            break;
    }
}

int main(void) {
    game_t game;
    struct timespec now, lastTick;
    int running = 1;

    srand((unsigned int)time(NULL));
    turnOnRaw();
    gameStart(&game);

    clock_gettime(CLOCK_MONOTONIC, &lastTick);

    while (running) {
        int key = readInput();

        if (key == 'q') {
            running = 0;
        } else if (key != -1 && !game.gameEnd) {
            handleKey(&game, key);
        }

        clock_gettime(CLOCK_MONOTONIC, &now);
        long dropInterval = getDropIntervalMs(game.score);
        if (!game.gameEnd && timespecDiffMs(&now, &lastTick) >= dropInterval) {
            gameTick(&game);
            lastTick = now;
        }

        renderDraw(&game);

        struct timespec sleepTime = { 0, TICK_MS * 1000000L };
        nanosleep(&sleepTime, NULL);
    }

    turnOffRaw();
    return 0;
}