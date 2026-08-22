#ifndef TERMINAL_H
#define TERMINAL_H

void disableRawMode(void);
void enableRawMode(void);

int getTerminalSize(int *rows, int *cols);
int getCursorPosition(int *rows, int *cols);

#endif
