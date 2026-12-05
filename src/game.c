#include <stdio.h>
#include <stdlib.h>
#include "game.h"
#include "field.h"
#include "piece.h"

#define HIGHSCORE_FILE "highscore.txt"

static long loadHighScore(void) {
    FILE *f = fopen(HIGHSCORE_FILE, "r");
    if (!f) {
        return 0;
    }
    long best = 0;
    if (fscanf(f, "%ld", &best) != 1 || best < 0) {
        best = 0;
    }
    fclose(f);
    return best;
}

static void saveHighScore(long highScore) {
    FILE *f = fopen(HIGHSCORE_FILE, "w");
    if (!f) {
        return;
    }
    fprintf(f, "%ld\n", highScore);
    fclose(f);
}

static void spawnNextPiece(game_t *game) {
    pieceSpawn(&game->currentPiece, game->nextType);
    game->nextType = rand() % AMOUNTTYPESPIECES;
}

void gameStart(game_t *game) {
    fieldInit(game);
    game->score = 0;
    game->highScore = loadHighScore();
    game->gameEnd = 0;
    game->holdType = -1;
    game->holdUsed = 0;
    game->nextType = rand() % AMOUNTTYPESPIECES;
    spawnNextPiece(game);
}

int tryMove(game_t *game, int dx, int dy, int drotation) {
    piece_t backUp = game->currentPiece;
    game->currentPiece.x += dx;
    game->currentPiece.y += dy;
    game->currentPiece.rotation = (game->currentPiece.rotation + drotation + AMOUNTROTATIONS) % AMOUNTROTATIONS;
    if (checkCollision(game, &game->currentPiece)) {
        game->currentPiece = backUp;
        return 0;
    }
    return 1;
}

static void lockAndSpawnNext(game_t *game) {
    pieceFixation(game);
    int lines = clearFullLines(game);
    if (lines > 0) {
        game->score += lines * 100;
        if (game->score > game->highScore) {
            game->highScore = game->score;
            saveHighScore(game->highScore);
        }
    }
    spawnNextPiece(game);
    game->holdUsed = 0;
    if (checkCollision(game, &game->currentPiece)) {
        game->gameEnd = 1;
    }
}

void gameTick(game_t *game) {
    if (game->gameEnd) {
        return;
    }
    if (!tryMove(game, 0, 1, 0)) {
        lockAndSpawnNext(game);
    }
}

void gameHardDrop(game_t *game) {
    if (game->gameEnd) {
        return;
    }
    while (tryMove(game, 0, 1, 0)) {
    }
    lockAndSpawnNext(game);
}

void gameHoldPiece(game_t *game) {
    if (game->gameEnd || game->holdUsed) {
        return;
    }

    int currentType = game->currentPiece.type;
    if (game->holdType == -1) {
        game->holdType = currentType;
        spawnNextPiece(game);
    } else {
        pieceSpawn(&game->currentPiece, game->holdType);
        game->holdType = currentType;
    }
    game->holdUsed = 1;

    if (checkCollision(game, &game->currentPiece)) {
        game->gameEnd = 1;
    }
}