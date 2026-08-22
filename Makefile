CC = gcc
SRC = src/sigHandler.c main.c src/terminal.c src/keyInput.c src/timerLogic.c src/dynArray.c src/outputScreen.c
CFLAGS = -Wall -Werror -Wextra -g -ggdb -pedantic

make:
	$(CC) $(CLFAGS) $(SRC) -o main

clean:
	rm main
