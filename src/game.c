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