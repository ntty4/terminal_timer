#ifndef TERMINAL_H
#define TERMINAL_H

#include <stdint.h>

void disableRawMode(void);
void enableRawMode(void);

int16_t getTerminalSize(int16_t *rows, int16_t *cols);
int16_t getCursorPosition(int16_t *rows, int16_t *cols);

#endif
