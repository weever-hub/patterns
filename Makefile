CC = gcc
CFLAGS = -g -Iinclude -Ilibs -Wall -Wextra -fsanitize=address,undefined -fno-omit-frame-pointer -MMD -MP -pthread 
LIB_DIR = lib
LDFLAGS = -fsanitize=address,undefined -fno-omit-frame-pointer
BUILD_DIR = build
TARGET = bin/traffic

# Library files
LIB_SRC = $(wildcard $(LIB_DIR)/*.c)
LIB_OBJ = $(LIB_SRC:.c=.o)
LIB_NAME = $(BUILD_DIR)/funclib.a

# Main program
MAIN_SRC = src/main.c
MAIN_OBJ = $(BUILD_DIR)/main.o

# Default target
all: $(TARGET)

# Build the static library
$(LIB_NAME): $(LIB_OBJ)
	ar rcs $@ $^
	@echo "Library created: $@"

# Compile library source files
$(LIB_OBJ): $(LIB_DIR)/%.o: $(LIB_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

# Compile main
$(MAIN_OBJ): $(MAIN_SRC) | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Link executable
$(TARGET): $(MAIN_OBJ) $(LIB_NAME)
	$(CC) $(LDFLAGS) -o $@ $^
	@echo "Executable created: $@"

# Create build directory
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# Clean build files
clean:
	rm -rf $(BUILD_DIR) $(TARGET) $(LIB_DIR)/*.o $(LIB_DIR)/*.d

.PHONY: all clean
