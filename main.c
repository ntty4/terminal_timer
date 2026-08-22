#include "header/globals.h"
#include "header/terminal.h"
#include "header/keyInput.h"
#include "header/sigHandler.h"
#include "header/outputScreen.h"
#include "header/timerLogic.h"

#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

struct timerVar T;

void initTimer(void) {
    if(write(STDOUT_FILENO, "\x1b[2J", 4) != 4) die("main-write");
    if(write(STDOUT_FILENO, "\x1b[H", 3) != 3) die("main-write");
    if (getTerminalSize(&T.screenRows, &T.screenCols) == -1) exit(-1);

    T.tt.hrs = 0;
    T.tt.min = 5;
    T.tt.sec = 0;
}

int main() {
    enableRawMode();
    initTimer();

    while(1) {
        draw();
        updateTime();
        parseInput();
    }
}
