#include <stdint.h>
#include <stdlib.h>

#include "../header/globals.h"

int8_t updateTime(struct dataTimer *dt) {

    if (dt->sec == 0 && dt->min == 0 && dt->hrs == 0) { exit(0); }
    if (dt->sec == 0) {
        if (dt->min--) { dt->sec = 59; }
        else if (dt->hrs--) { dt->min = 59; dt->sec = 59; }
    }
    dt->sec--;
}
