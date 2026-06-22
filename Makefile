CC := gcc
CFLAGS := -g -Wall 

RM := rm -rf


SRC_DIR := ./src
BUILD_DIR := ./build

SRC := $(wildcard $(SRC_DIR)/*.c)


OBJ := $(patsubst $(SRC_DIR)/%.c, $(BUILD_DIR)/%.o, $(SRC))

OUT := addressbook

all: $(OUT)

$(OUT): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(OUT)

test:
	$(CC) $(CFLAGS) $(SRC) -o $(OUT)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	mkdir -p $(dir $@)
	$(CC) $ $(CFLAGS) -c $< -o $@

.PHONY: clean
clean:
	$(RM) $(BUILD_DIR) $(OUT) 



