#include <stdint.h>
#include <unistd.h>
#include <stdlib.h>
#include <errno.h>

#include "../header/sigHandler.h"

int8_t termInput(void) {
    int8_t c;
    int8_t nread;
    while(nread = read(STDIN_FILENO, &c, 1) != 1) {
        if (nread == -1 && errno != EAGAIN) die("keyInput-read");
    }
    return c;
}

void parseInput() {
    int8_t key = termInput();
    switch (key) {
        case 'q': exit(0);
    }
}

