#ifndef DYNARRAY_H
#define DYNARRAY_H

typedef struct dyarr {
    char *buff;
    int len;
} dyarr;

void dyAppend(dyarr *darr, int8_t *s, int16_t len);
void dyFree(dyarr *darr);

#endif
