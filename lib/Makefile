CC := gcc
CFLAGS := -fpic 
LDFLAGS := -shared

BUILD_DIR := ../build

SRC := $(wildcard *.c)

OBJ := $(patsubst %.c, $(BUILD_DIR)/%.o, $(SRC))
OUT := ./liblinkedlist.so


INSTALL_DIR := /usr/local/lib
UNINSTALL_PATH := $(INSTALL_DIR)/liblinkedlist.so

.PHONY: install uninstall clean

all: $(OUT)

$(OUT): $(OBJ)
	$(CC) $(LDFLAGS) -o $@ $^

$(BUILD_DIR)/%.o: %.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

install: $(OUT)
	cp $(OUT) $(INSTALL_DIR)/
	ldconfig

uninstall:
	$(RM) $(UNINSTALL_PATH)
	ldconfig

clean:
	$(RM) $(OUT) $(OBJ)



