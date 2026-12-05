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

void pieceFixation(game_t *game) {
    piece_t *p = &game->currentPiece;
    for (int py = 0; py < PIECENETSIZE; py++) {
        for (int px = 0; px < PIECENETSIZE; px++) {
            if (!pieceGetCell(p->type, p->rotation, px, py)) {
                continue;
            }
            int fx = p->x + px;
            int fy = p->y + py;
            if (fy >= 0 && fy < FIELDHEIGHT && fx >= 0 && fx < FIELDWIDTH) {
                game->cells[fy][fx] = p->type + 1;
            }
        }
    }
}

static int checkRowFill(game_t *game, int row) {
    for (int x = 0; x < FIELDWIDTH; x++) {
        if (game->cells[row][x] == 0) {
            return 0;
        }
    }
    return 1;
}

static void clearFullRow(game_t *game, int row) {
    for (int y = row; y > 0; y--) {
        for (int x = 0; x < FIELDWIDTH; x++) {
            game->cells[y][x] = game->cells[y - 1][x];
        }
    }
    for (int x = 0; x < FIELDWIDTH; x++) {
        game->cells[0][x] = 0;
    }
}

int clearFullLines(game_t *game) {
    int y = FIELDHEIGHT - 1;
    int cleared = 0;
    while (y >= 0) {
        if (checkRowFill(game, y)) {
            clearFullRow(game, y);
            cleared++;
        } else {
            y--;
        }
    }
    return cleared;
}