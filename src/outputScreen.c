#include <unistd.h>
#include <stdio.h>
#include <stdint.h>

#include "../header/dynArray.h"
#include "../header/globals.h"

#define SQ_ROW 5
#define SQ_COL 15 

extern struct timerVar T;



static void createSquare(dyarr *darr) {
    uint16_t startX = (T.screenCols - SQ_COL) /2;
    uint16_t startY = (T.screenRows - SQ_ROW) /2;

    int8_t buff[32];
    for (int y = 0; y < SQ_ROW; y++) {
        for (int x = 0; x < SQ_COL; x++) {
            int snlen = snprintf(
                buff, sizeof(buff),
                "\x1b[%d;%dH\u2588",
                startY + y, startX + x
            );
            dyAppend(darr, buff, snlen);
        }
        dyAppend(darr, "\n", 1);
    }
}

void draw(void) {
    dyarr darr = {NULL, 0};
    createSquare(&darr);
    write(STDOUT_FILENO, darr.buff, darr.len);
}
