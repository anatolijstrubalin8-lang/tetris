#ifndef FIELDH
#define FIELDH

#include "tetris.h"

void fieldInit(game_t * gameStructure);

int checkCollision(game_t * game, piece_t * piece);

void pieceFixation (game_t *  game);

int clearFullLines(game_t *game);








#endif