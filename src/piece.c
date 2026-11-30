#include "tetris.h"
#include "piece.h"

static const char * piecesTable [AMOUNTTYPESPIECES][AMOUNTROTATIONS][PIECENETSIZE] = {
        // I
    {
        {"....", "XXXX", "....", "...."},
        {"..X.", "..X.", "..X.", "..X."},
        {"....", "....", "XXXX", "...."},
        {".X..", ".X..", ".X..", ".X.."}
    },
    // O 
    {
        {".XX.", ".XX.", "....", "...."},
        {".XX.", ".XX.", "....", "...."},
        {".XX.", ".XX.", "....", "...."},
        {".XX.", ".XX.", "....", "...."}
    },
    // T
    {
        {".X..", "XXX.", "....", "...."},
        {".X..", ".XX.", ".X..", "...."},
        {"....", "XXX.", ".X..", "...."},
        {".X..", "XX..", ".X..", "...."}
    },
    // S
    {
        {".XX.", "XX..", "....", "...."},
        {".X..", ".XX.", "..X.", "...."},
        {"....", ".XX.", "XX..", "...."},
        {"X...", "XX..", ".X..", "...."}
    },
    // Z
    {
        {"XX..", ".XX.", "....", "...."},
        {"..X.", ".XX.", ".X..", "...."},
        {"....", "XX..", ".XX.", "...."},
        {".X..", "XX..", "X...", "...."}
    },
    // J
    {
        {"X...", "XXX.", "....", "...."},
        {".XX.", ".X..", ".X..", "...."},
        {"....", "XXX.", "..X.", "...."},
        {".X..", ".X..", "XX..", "...."}
    },
    // L
    {
        {"..X.", "XXX.", "....", "...."},
        {".X..", ".X..", ".XX.", "...."},
        {"....", "XXX.", "X...", "...."},
        {"XX..", ".X..", ".X..", "...."}
    }



};

int pieceGetCell (int pieceType, int rotationNumber, int px, int py) {
    return piecesTable [pieceType] [rotationNumber][py][px] == 'X';

}

void pieceSpawn ( piece_t* piece, int pieceType) {
    piece->type = pieceType;
    piece->rotation = 0;
    piece->y = 0;
    piece->x = FIELDWIDTH/2 - PIECENETSIZE /2;
}