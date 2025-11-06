CC=gcc
CFLAGS=-std=c99 -O2 -Wall -Wextra
INCLUDES=-Iinclude
SRCS=$(wildcard src/*.c)
OBJS=$(SRCS:.c=.o)
BIN=college_mgmt

all: $(BIN)

$(BIN): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

src/%.o: src/%.c include/*.h
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	del src\*.o $(BIN).exe 2>nul || true

run: all
	.\$(BIN).exe
