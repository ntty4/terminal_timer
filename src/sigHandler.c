#include <errno.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>

void die(int8_t *s) {
    write(STDOUT_FILENO, "\x1b[2J", 4);
    write(STDOUT_FILENO, "\x1b[H", 3);
    write(STDOUT_FILENO, "\x1b[?25h", 6);
    perror(s);
    exit(-1);
}
