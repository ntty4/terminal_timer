#ifndef OUTPUTSCREEN_H
#define OUTPUTSCREEN_H

#include "dynArray.h"

void draw(struct termSize *ts, struct dataTimer *dt);
void time2Screen(dyarr *darr, struct termSize *ts, struct dataTimer *dt);

#endif
