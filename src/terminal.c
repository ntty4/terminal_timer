#include <stdint.h>
#include <termios.h>
#include <sys/ioctl.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>

#include "../header/globals.h"
#include "../header/sigHandler.h"

extern struct timerVar T;

void disableRawMode(void) {
    if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &T.orig) == -1) die("terminal-tcsetattr1");
    clear();
}

void enableRawMode(void) {
    if (tcgetattr(STDIN_FILENO, &T.orig) == -1) die("terminal-tcgetattr1");
    atexit(disableRawMode);

    struct termios raw = T.orig;
    raw.c_iflag &= ~(IXON | ICRNL | ISTRIP | BRKINT | INPCK);
    raw.c_oflag &= ~(OPOST);
    raw.c_cflag |= (CS8);
    raw.c_lflag &= ~(ISIG | ICANON | ECHO | IEXTEN );
    raw.c_cc[VMIN] = 0;
    raw.c_cc[VTIME] = 10;

    if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw) == -1) die("terminal-tcsetattr2");
}

uint16_t getCursorPosition(int16_t *rows, int16_t *cols) {
    if (write(STDOUT_FILENO, "\x1b[6n", 4) != 4) return -1;
    uint8_t buff[16];
    uint16_t itr = 0;
    while (itr < sizeof(buff) && (read(STDIN_FILENO, &buff[itr], 1) == 1)) {
        if(buff[itr] == 'R') break;
        itr++;
    }
    buff[itr] = '\0';

    // \x1b[2;2R
    if (buff[0] != '\x1b') return -1;
    if (buff[1] != '[') return -1;
    if (sscanf(&buff[2], "%d;%d", rows, cols) != 2) return -1;
    return 1;
}

int16_t getTerminalSize(int16_t *rows, int16_t *cols) {
    struct winsize w;
    if (ioctl(STDIN_FILENO, TIOCGWINSZ, &w) == -1) {
        if (write(STDOUT_FILENO, "\x1b[999C\x1b[999B",  12) != 12) return -1;
        return getCursorPosition(rows, cols);
    }
    *rows = w.ws_row;
    *cols = w.ws_col;
    return 1;
}
