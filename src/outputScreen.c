#include <unistd.h>
#include <stdio.h>
#include <stdint.h>

#include "../header/dynArray.h"
#include "../header/globals.h"

#define SQ_ROW 5
#define SQ_COL 30

extern struct timerVar T;


static void createSquare(dyarr *darr, struct termSize *ts) {
    uint16_t startX = (ts->screenCols - SQ_COL) /2;
    uint16_t startY = (ts->screenRows - SQ_ROW) /2;

    int8_t buff[32];
    for (int16_t y = 0; y < SQ_ROW; y++) {
        for (int16_t x = 0; x < SQ_COL; x++) {
            int16_t snlen = snprintf(
                buff, sizeof(buff),
                "\x1b[%d;%dH\u2588",
                startY + y, startX + x
            );
            dyAppend(darr, buff, snlen);
        }
        dyAppend(darr, "\n", 1);
    }
}

void numAppend(dyarr *darr, int16_t num, int16_t x_offset, int16_t y_offset) {
    if (num < '0' || num > ':') return;

    const uint16_t digit_patterns[] = {
        0x7B6F, // 111 101 101 101 111
        0x2492, // 010 010 010 010 010
        0x73E7, // 111 001 111 100 111
        0x73CF, // 111 001 111 001 111
        0x5BC9, // 101 101 111 001 001
        0x79CF, // 111 100 111 001 111
        0x79EF, // 111 100 111 101 111
        0x7249, // 111 001 010 010 010
        0x7BEF, // 111 101 111 101 111
        0x7Bcf, // 111 101 111 001 111
        0x410   // 000 010 000 010 000
    };

    uint16_t pattern = digit_patterns[num - '0'];
    uint8_t buff[32];

    for (int y = 0; y < 5; y++) {
        for (int x = 0; x < 3; x++) {
            uint16_t bitPos = 14 - (3*y + x);

            /* im moving on the right for check 
             * this position, becuse i need to make
             * the most important digit in the position of
             * less important digit at first */
            if ((pattern >> bitPos) & 1) {
                uint16_t snLne = snprintf (
                    buff, sizeof(buff), "\x1b[%d;%dH%s\x1b[K",
                    y + y_offset, x + x_offset, "\u2588"
                );
                dyAppend(darr, buff, snLne);
            }
        }
    }
}

void time2Screen(dyarr *darr, struct termSize *ts, struct dataTimer *dt) {
    uint8_t strTime[64];

    uint16_t x_offset = (ts->screenCols - SQ_COL) / 2;
    uint16_t y_offset = (ts->screenRows - SQ_ROW) / 2;

    uint16_t len = snprintf(
        strTime, sizeof(strTime),
        "%02d:%02d:%02d", dt->hrs, dt->min, dt->sec
    );

    for (uint16_t idx = 0; idx < len; idx++) {
            numAppend(darr, strTime[idx], x_offset + idx * 4, y_offset);
    }
} 

void draw(struct termSize *ts, struct dataTimer *dt) {
    dyarr darr = {NULL, 0};
    time2Screen(&darr, ts, dt);
    write(STDOUT_FILENO, darr.buff, darr.len);
}
