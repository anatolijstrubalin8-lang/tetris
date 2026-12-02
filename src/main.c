#include <stdio.h>
#include "terminal.h"
#include "field.h"
#include "piece.h"


int main (void) {
   // turnOnRaw();
    srand(unsigned int (time(NULL)));
    game_t currentGame;
    fieldInit(&currentGame);
    for (int py=0;py< PIECENETSIZE; py++) {
        for (int px = 0; px<PIECENETSIZE; px++) {
            if (pieceGetCell(2,0,px,py)) {
                printf("X");

            }
            else {
                printf(".");
            }
        }
        printf("\n");
    }
    return 0;
    // printf("Press keys (q to quit):\r\n");
    // while (1) {
    //     int key = readInput();
    //     if (key != -1) {
    //         if (key == 'q') {
    //             printf("Game have stopped by user\r\n");
    //             break;
    //         }
    //         printf("%4d\r\n",key);
    //     }
    // }
    // turnOffRaw();
    // return 0;
}