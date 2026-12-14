CC = gcc
CFLAGS = -Wall -Wextra -g -Iinclude
SRC = $(shell find src -name "*.c")
BIN = emu

all: $(BIN)

$(BIN): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(BIN)

run: all
	./$(BIN)

clean:
	rm -f $(BIN)

.PHONY: all run clean
