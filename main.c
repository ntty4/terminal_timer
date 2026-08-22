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
    if(write(STDOUT_FILENO, "\x1b[?25l", 6) != 6) die("main-write");
    if (getTerminalSize(&T.ts.screenRows, &T.ts.screenCols) == -1) exit(-1);

    T.dt.hrs = 0;
    T.dt.min = 5;
    T.dt.sec = 0;
}

int main() {
    enableRawMode();
    initTimer();

    while(1) {
        draw(&T.ts, &T.dt);
        updateTime(&T.dt);
        parseInput();
    }
}
