# Project: console-tic-tac-toe
# Author: Mobin Yousefi (GitHub: https://github.com/mobinyousefi-cs)
# License: MIT License

CC      := gcc
CFLAGS  := -std=c11 -Wall -Wextra -Wpedantic -O2
INCLUDES:= -Iinclude
SRC_DIR := src
TEST_DIR:= tests
BIN_DIR := bin
BUILD_DIR := build

APP_NAME := tictactoe
TEST_NAME := test_game

SRC_FILES := $(SRC_DIR)/main.c $(SRC_DIR)/game.c $(SRC_DIR)/ui.c
OBJ_FILES := $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(SRC_FILES))

TEST_SRC  := $(TEST_DIR)/test_game.c $(SRC_DIR)/game.c
TEST_OBJS := $(patsubst %.c,$(BUILD_DIR)/%.o,$(TEST_SRC))

.PHONY: all clean run test

all: $(BIN_DIR)/$(APP_NAME)

$(BIN_DIR)/$(APP_NAME): $(OBJ_FILES) | $(BIN_DIR)
	$(CC) $(CFLAGS) $(INCLUDES) -o $@ $^

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(BUILD_DIR)/%.o: $(TEST_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(BIN_DIR):
	mkdir -p $(BIN_DIR)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

run: $(BIN_DIR)/$(APP_NAME)
	./$(BIN_DIR)/$(APP_NAME)

test: $(BIN_DIR)/$(TEST_NAME)

$(BIN_DIR)/$(TEST_NAME): $(TEST_OBJS) | $(BIN_DIR)
	$(CC) $(CFLAGS) $(INCLUDES) -o $@ $^

clean:
	rm -rf $(BUILD_DIR) $(BIN_DIR)
