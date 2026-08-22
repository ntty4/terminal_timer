#ifndef GLOBALS_H
#define GLOBALS_H

#include <termios.h>
#include <stdint.h>

struct dataTimer {
    int8_t hrs;
    int8_t min;
    int8_t sec;
};

struct termSize {
    int16_t screenRows;
    int16_t screenCols;
};

struct timerVar {
    struct termSize ts;
    struct dataTimer dt;
    struct termios orig;
};

#endif
