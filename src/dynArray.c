#include <stdlib.h>
#include <string.h>

#include "../header/dynArray.h"

void dyAppend(dyarr *darr, int8_t *s, int16_t len) {
    int8_t *new_buff = realloc(darr->buff, sizeof(int8_t) * (darr->len + len ));

    memcpy(&new_buff[darr->len], s, len);
    darr->buff = new_buff;
    darr->len += len;
}
void dyFree(dyarr *darr) {
    free(darr->buff);
}
