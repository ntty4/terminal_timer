#ifndef GLOBALS_H
#define GLOBALS_H

#include <termios.h>
#include <stdint.h>

struct termTime {
    int8_t hrs;
    int8_t min;
    int8_t sec;
};

struct timerVar {
    int screenRows;
    int screenCols;
    struct termTime tt;
    struct termios orig;
};

#endif
