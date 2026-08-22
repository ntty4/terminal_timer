#include <stdint.h>
#include <stdlib.h>

#include "../header/globals.h"

extern struct timerVar T;

int8_t updateTime(void) {

    if (T.tt.sec == 0 && T.tt.min == 0 && T.tt.hrs == 0) { exit(0); }
    if (T.tt.sec == 0) {
        if (T.tt.min--) { T.tt.sec = 59; }
        else if (T.tt.hrs--) { T.tt.min = 59; T.tt.sec = 59; }
    }
    T.tt.sec--;
}
