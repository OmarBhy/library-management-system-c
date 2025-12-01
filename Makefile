# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -Iinclude -I/usr/include/postgresql
LDFLAGS = -lpq

# Directories
SRC_DIR = src
INC_DIR = include
BUILD_DIR = build

# Source files
SRCS = main.c $(SRC_DIR)/db.c $(SRC_DIR)/books.c $(SRC_DIR)/users.c $(SRC_DIR)/borrow.c

# Object files
OBJS = $(BUILD_DIR)/main.o $(BUILD_DIR)/db.o $(BUILD_DIR)/books.o $(BUILD_DIR)/users.o $(BUILD_DIR)/borrow.o

# Target executable
TARGET = $(BUILD_DIR)/library_manager

# Default target
all: $(TARGET)

# Build the executable
$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET) $(LDFLAGS)
	@echo "Build complete! Run with: ./$(TARGET)"

# Compile main.c
$(BUILD_DIR)/main.o: main.c $(INC_DIR)/db.h $(INC_DIR)/books.h $(INC_DIR)/users.h $(INC_DIR)/borrow.h
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c main.c -o $(BUILD_DIR)/main.o

# Compile db.c
$(BUILD_DIR)/db.o: $(SRC_DIR)/db.c $(INC_DIR)/db.h
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $(SRC_DIR)/db.c -o $(BUILD_DIR)/db.o

# Compile books.c
$(BUILD_DIR)/books.o: $(SRC_DIR)/books.c $(INC_DIR)/books.h $(INC_DIR)/db.h
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $(SRC_DIR)/books.c -o $(BUILD_DIR)/books.o

# Compile users.c
$(BUILD_DIR)/users.o: $(SRC_DIR)/users.c $(INC_DIR)/users.h $(INC_DIR)/db.h
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $(SRC_DIR)/users.c -o $(BUILD_DIR)/users.o

# Compile borrow.c
$(BUILD_DIR)/borrow.o: $(SRC_DIR)/borrow.c $(INC_DIR)/borrow.h $(INC_DIR)/db.h $(INC_DIR)/books.h $(INC_DIR)/users.h
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $(SRC_DIR)/borrow.c -o $(BUILD_DIR)/borrow.o

# Clean build files
clean:
	rm -rf $(BUILD_DIR)/*.o $(TARGET)
	@echo "Clean complete!"

# Clean and rebuild
rebuild: clean all

# Run the program
run: $(TARGET)
	./$(TARGET)

.PHONY: all clean rebuild run
