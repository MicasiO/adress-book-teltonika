CC := gcc

BUILD_DIR := ../build
LIB_DIR := ../lib

LDLIBS := -llinkedlist
LDFLAGS := -L$(LIB_DIR) -Wl,-rpath=$(abspath $(LIB_DIR))

CFLAGS := -g -Wall 

OUT := ../addressbook

SRC := $(wildcard *.c)
OBJ := $(patsubst %.c, $(BUILD_DIR)/%.o, $(SRC))

all: $(OUT)

$(OUT): $(OBJ)
	$(CC) $(LDFLAGS) $(CFLAGS) $^ $(LDLIBS) -o $@

$(BUILD_DIR)/%.o: %.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

.PHONY: clean
clean:
	$(RM) $(OBJ) $(OUT)
