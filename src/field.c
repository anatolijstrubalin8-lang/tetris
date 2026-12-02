#include <string.h>
#include "field.h"
#include "piece.h"

void fieldInit(game_t * gameStructure) {
    memset(gameStructure->cells,0,sizeof(gameStructure->cells));
}

int checkCollision(game_t * game,piece_t * piece) {
    for (int py = 0; py < PIECENETSIZE; ++py) {
        for (int px = 0; px < PIECENETSIZE; ++px) {
            if (!pieceGetCell(piece->type,piece->rotation,px,py)) {
                continue;
            }
            int globalX = piece->x + px;
            int globalY = piece->y + py;
            if (globalX < 0 || globalX>= FIELDWIDTH || globalY>= FIELDHEIGHT || (globalY >= 0 && game->cells[globalY][globalX] != 0)) {
                return 1;
            }
        }
    }
    return 0;
}