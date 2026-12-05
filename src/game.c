#include <stdlib.h>
#include "game.h"
#include "field.h"
#include "piece.h"
#include "tetris.h"

static void randomSpawn (game_t * game) {
    int randomPiece = rand() %  AMOUNTTYPESPIECES;
    pieceSpawn(&game->currentPiece,randomPiece);

}
void gameStart (game_t * game) {
    fieldInit(game);
    game->score = 0;
    game->gameEnd = 0;
    randomSpawn(game);
}

int tryMove (game_t * game, int dx, int dy, int drotation) {
    piece_t backUp = game -> currentPiece;
    game->currentPiece.x +=dx;
    game ->currentPiece.y += dy;
    int currentRotation  =  game -> currentPiece.rotation;
    currentRotation = (currentRotation + drotation + AMOUNTROTATIONS)%AMOUNTROTATIONS;
    game->currentPiece.rotation = currentRotation;
    if (checkCollision(game, &(game->currentPiece))) {
        game-> currentPiece = backUp;
        return 0;
    }
    return 1;
}

static void lockAndSpawnNext(game_t *game) {
    pieceFixation(game);
    int lines = clearFullLines(game);
    if (lines > 0) {
        game->score += lines * 100;
    }
    randomSpawn(game);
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