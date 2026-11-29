#ifndef TETRIS_H
#define TETRIS_H


#define FIELDWIDTH 10
#define FIELDHEIGHT 20
#define AMOUNTTYPESFIGURES 7
#define FIGURENETSIZE 4
#define AMOUNTROTATIONS 4


typedef struct {
    int type;
    int rotation;
    int x;
    int y;
} piece_t;

typedef struct {
    int cells[FIELDHEIGHT][FIELDWIDTH];
    piece_t currentPiece;
    long score;
    int gameEnd;
} game_t;



#endif