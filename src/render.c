#include <stdio.h>
#include "render.h"
#include "piece.h"

static void buildDisplayGrid(game_t *game, int grid[FIELDHEIGHT][FIELDWIDTH]) {
    for (int y = 0; y < FIELDHEIGHT; y++) {
        for (int x = 0; x < FIELDWIDTH; x++) {
            grid[y][x] = game->cells[y][x];
        }
    }

    piece_t *p = &game->currentPiece;
    for (int y = 0; y < PIECENETSIZE; y++) {
        for (int x = 0; x < PIECENETSIZE; x++) {
            if (!pieceGetCell(p->type, p->rotation, x, y)) {
                continue;
            }
            int fx = p->x + x;
            int fy = p->y + y;
            if (fx >= 0 && fx < FIELDWIDTH && fy >= 0 && fy < FIELDHEIGHT) {
                grid[fy][fx] = p->type + 1;
            }
        }
    }
}

void renderDraw(game_t *game) {
    int grid[FIELDHEIGHT][FIELDWIDTH];
    buildDisplayGrid(game, grid);

    printf("\x1b[H\x1b[2J");
    printf("Score: %ld\r\n", game->score);

    printf("+");
    for (int x = 0; x < FIELDWIDTH; x++) {
        printf("--");
    }
    printf("+\r\n");

    for (int y = 0; y < FIELDHEIGHT; y++) {
        printf("|");
        for (int x = 0; x < FIELDWIDTH; x++) {
            printf("%s", grid[y][x] ? "[]" : "  ");
        }
        printf("|\r\n");
    }

    printf("+");
    for (int x = 0; x < FIELDWIDTH; x++) {
        printf("--");
    }
    printf("+\r\n");

    if (game->gameEnd) {
        printf("GAME OVER\r\n");
    }
    printf("a/d - move, w - rotate, s - soft drop, space - hard drop, q - quit\r\n");
    fflush(stdout);
}