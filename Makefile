CC = gcc

SRC = $(wildcard src/*.c)
OBJ=$(SRC:%.c=%.o)
OUT = addressbook

CFLAGS= -g -Wall -fsanitize=address,leak,undefined


all: test

test:
	$(CC) $(CFLAGS) $(SRC) -o $(OUT)

clean:
	rm -f $(OUT)



