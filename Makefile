CC = gcc

SRC = $(wildcard src/*.c)
OBJ=$(SRC:%.c=%.o)
OUT = addressbook

CFLAGS= -g -Wall 


all: test

test:
	$(CC) $(CFLAGS) $(SRC) -o $(OUT)

clean:
	rm -f $(OUT)



