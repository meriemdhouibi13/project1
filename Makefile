# Makefile for Linked List Project
# Demonstrates proper C project structure and compilation

CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g -pedantic
IFLAGS = -I.

SRC_DIR = src
OBJ_DIR = obj
BIN_DIR = bin

SOURCES = $(SRC_DIR)/main.c $(SRC_DIR)/linked_list.c
OBJECTS = $(OBJ_DIR)/main.o $(OBJ_DIR)/linked_list.o
TARGET = $(BIN_DIR)/linked_list

.PHONY: all clean run debug help

all: $(TARGET)

$(BIN_DIR):
	mkdir -p $(BIN_DIR)

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) $(IFLAGS) -c $< -o $@

$(TARGET): $(OBJECTS) | $(BIN_DIR)
	$(CC) $(CFLAGS) -o $@ $^
	@echo "Build successful! Executable: $(TARGET)"

run: $(TARGET)
	./$(TARGET)

debug: CFLAGS += -DDEBUG
debug: clean $(TARGET)
	@echo "Debug build complete"

clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)
	@echo "Clean complete"

help:
	@echo "Available targets:"
	@echo "  make all    - Build the project"
	@echo "  make run    - Build and run"
	@echo "  make clean  - Remove build artifacts"
	@echo "  make debug  - Build with debug symbols"
	@echo "  make help   - Show this help"
