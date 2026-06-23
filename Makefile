CC := gcc

RM := rm -rf

SRC_DIR := ./src
BUILD_DIR := ./build
LIB_DIR := ./lib

.PHONY: clean all src libs 

all: src

src: libs
	$(MAKE) -C $(SRC_DIR)

libs:
	$(MAKE) -C $(LIB_DIR)

clean:
	$(MAKE) -C $(LIB_DIR) clean
	$(MAKE) -C $(SRC_DIR) clean
	$(RM) $(BUILD_DIR) 



