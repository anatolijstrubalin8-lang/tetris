#include <termios.h>
#include <unistd.h>
#include "terminal.h"

static struct termios origTermios;

void turnOnRaw (void) {
    struct termios currentTermios;
    tcgetattr(STDIN_FILENO, &origTermios);
    currentTermios = origTermios;
    currentTermios.c_lflag &= ~(ECHO | ICANON);
    currentTermios.c_cc[VMIN] = 0;
    currentTermios.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO,TCSAFLUSH,&currentTermios);

}

void turnOffRaw (void) {
    tcsetattr(STDIN_FILENO,TCSAFLUSH,&origTermios);
}

int readInput (void) {
    unsigned char inputChar;
    ssize_t readChar = read(STDIN_FILENO,&inputChar,1);
    if (readChar <= 0) {
        return -1;
    }
    else {
        return inputChar;
    }

}