CC := gcc
CFLAGS := -fpic 
LDFLAGS := -shared

RM := rm -f

BUILD_DIR := ../build

SRC := $(wildcard *.c)

OBJ := $(patsubst %.c, $(BUILD_DIR)/%.o, $(SRC))
OUT := ./liblinkedlist.so

INSTALL_DIR := /usr/local/lib


all: $(OUT)

$(OUT): $(OBJ)
	$(CC) $(LDFLAGS) -o $@ $^
	sudo cp $(OUT) $(INSTALL_DIR)/
	sudo ldconfig

$(BUILD_DIR)/%.o: %.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

.PHONY: clean
clean:
	$(RM) $(OUT) $(OBJ)



