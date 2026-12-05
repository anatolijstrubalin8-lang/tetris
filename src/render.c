#include <stdio.h>
#include "render.h"
#include "piece.h"
#include "field.h"

static piece_t getGhostPiece(game_t *game) {
    piece_t ghost = game->currentPiece;
    if (checkCollision(game, &ghost)) {
        return ghost;
    }
    while (1) {
        ghost.y++;
        if (checkCollision(game, &ghost)) {
            ghost.y--;
            break;
        }
    }
    return ghost;
}

static void drawPieceOnGrid(int grid[FIELDHEIGHT][FIELDWIDTH], piece_t *p, int value) {
    for (int y = 0; y < PIECENETSIZE; y++) {
        for (int x = 0; x < PIECENETSIZE; x++) {
            if (!pieceGetCell(p->type, p->rotation, x, y)) {
                continue;
            }
            int fx = p->x + x;
            int fy = p->y + y;
            if (fx >= 0 && fx < FIELDWIDTH && fy >= 0 && fy < FIELDHEIGHT) {
                grid[fy][fx] = value;
            }
        }
    }
}

static void buildDisplayGrid(game_t *game, int grid[FIELDHEIGHT][FIELDWIDTH]) {
    for (int y = 0; y < FIELDHEIGHT; y++) {
        for (int x = 0; x < FIELDWIDTH; x++) {
            grid[y][x] = game->cells[y][x];
        }
    }

    if (!game->gameEnd) {
        piece_t ghost = getGhostPiece(game);
        drawPieceOnGrid(grid, &ghost, -1);
    }

    drawPieceOnGrid(grid, &game->currentPiece, game->currentPiece.type + 1);
}

void renderDraw(game_t *game) {
    int grid[FIELDHEIGHT][FIELDWIDTH];
    buildDisplayGrid(game, grid);

    printf("\x1b[H\x1b[2J");
    printf("Score: %ld   Best: %ld\r\n", game->score, game->highScore);

    printf("+");
    for (int x = 0; x < FIELDWIDTH; x++) {
        printf("--");
    }
    printf("+\r\n");

    for (int y = 0; y < FIELDHEIGHT; y++) {
        printf("|");
        for (int x = 0; x < FIELDWIDTH; x++) {
            if (grid[y][x] == -1) {
                printf("::");
            } else if (grid[y][x] > 0) {
                printf("[]");
            } else {
                printf("  ");
            }
        }
        printf("|");

        if (y == 0) {
            printf("   NEXT:");
        } else if (y >= 1 && y <= PIECENETSIZE) {
            printf("   ");
            for (int x = 0; x < PIECENETSIZE; x++) {
                printf("%s", pieceGetCell(game->nextType, 0, x, y - 1) ? "[]" : "  ");
            }
        } else if (y == 6) {
            printf("   HOLD:");
        } else if (y == 7 && game->holdType == -1) {
            printf("   (empty)");
        } else if (y >= 7 && y < 7 + PIECENETSIZE && game->holdType != -1) {
            printf("   ");
            for (int x = 0; x < PIECENETSIZE; x++) {
                printf("%s", pieceGetCell(game->holdType, 0, x, y - 7) ? "[]" : "  ");
            }
        }

        printf("\r\n");
    }

    printf("+");
    for (int x = 0; x < FIELDWIDTH; x++) {
        printf("--");
    }
    printf("+\r\n");

    if (game->gameEnd) {
        printf("GAME OVER\r\n");
    }
    printf("a/d - move, w - rotate, s - soft drop, space - hard drop, c - hold, q - quit\r\n");
    fflush(stdout);
}