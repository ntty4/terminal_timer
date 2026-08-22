#include <errno.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>

void clear(void) {
    write(STDOUT_FILENO, "\x1b[2J", 4);
    write(STDOUT_FILENO, "\x1b[H", 3);
    write(STDOUT_FILENO, "\x1b[?25h", 6);
}

void die(int8_t *s) {
    clear();
    perror(s);
    exit(-1);
}

void term_exit(void) {
    write(STDOUT_FILENO, "\x1b[2J", 4);
    write(STDOUT_FILENO, "\x1b[H", 3);
    write(STDOUT_FILENO, "\x1b[?25h", 6);
    exit(0);
}
