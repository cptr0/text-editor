CC = g++
CFLAGS = -Wall -lncurses

SRC = ./src
BIN = bin

all:
	mkdir -p $(BIN)
	$(CC) $(SRC)/*.c -o $(BIN)/te $(CFLAGS)
	cd $(BIN) && ./te
