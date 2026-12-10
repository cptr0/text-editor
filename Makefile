CC = g++
CFLAGS = -Wall -lncurses

SRC = ./src
BIN = bin

all:
	$(CC) $(SRC)/*.c -o $(BIN)/te $(CFLAGS)
	cd $(BIN) && ./te
