#ifndef GAME_H
#define GAME_H

#include "tetris.h"

void gameStart(game_t *game);

int tryMove(game_t *game, int dx, int dy, int drotation);

void gameTick(game_t *game);

void gameHardDrop(game_t *game);

void gameHoldPiece(game_t *game);

#endif