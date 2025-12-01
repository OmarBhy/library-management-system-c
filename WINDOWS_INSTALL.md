# Windows Installation Guide

## Option 1: WSL2 (Recommended for Linux-based development)

### Install WSL2
```powershell
# Run in PowerShell as Administrator
wsl --install
```

After restart, open Ubuntu and run:
```bash
# Update packages
sudo apt update

# Install build tools and PostgreSQL library
sudo apt install build-essential libpq-dev

# Navigate to your project
cd "/mnt/c/Users/Omar/Documents/Gestion d'une Bibliothèque"

# Build the project
make

# Run the program
./build/library_manager
```

---

## Option 2: MinGW-w64 (Native Windows compilation)

### Install MSYS2
1. Download from: https://www.msys2.org/
2. Install to `C:\msys64`
3. Open "MSYS2 MINGW64" terminal and run:

```bash
# Update package database
pacman -Syu

# Install development tools
pacman -S mingw-w64-x86_64-gcc mingw-w64-x86_64-postgresql

# Navigate to project
cd "/c/Users/Omar/Documents/Gestion d'une Bibliothèque"

# Build (need to modify Makefile slightly)
make
```

### Modify Makefile for MinGW:
Change line 3 to:
```makefile
CFLAGS = -Wall -Wextra -Iinclude -I/mingw64/include
```

Change line 4 to:
```makefile
LDFLAGS = -L/mingw64/lib -lpq -lws2_32 -lsecur32
```

---

## Option 3: Visual Studio (Windows native)

### Install Visual Studio 2022
1. Download Community Edition: https://visualstudio.microsoft.com/
2. Install with "Desktop development with C++" workload

### Install PostgreSQL libpq for Windows
1. Download PostgreSQL installer: https://www.postgresql.org/download/windows/
2. Install only the "Command Line Tools" component (includes libpq)
3. Default install path: `C:\Program Files\PostgreSQL\16`

### Create Visual Studio Project
1. Open VS Code
2. Install "C/C++" extension (ms-vscode.cpptools)
3. Install "Makefile Tools" extension (ms-vscode.makefile-tools)

### Update Makefile for Windows:
```makefile
# Compiler and flags (Windows)
CC = gcc
CFLAGS = -Wall -Wextra -Iinclude -I"C:/Program Files/PostgreSQL/16/include"
LDFLAGS = -L"C:/Program Files/PostgreSQL/16/lib" -lpq -lws2_32 -lsecur32

# Directories
SRC_DIR = src
INC_DIR = include
BUILD_DIR = build

# Source files
SRCS = main.c $(SRC_DIR)/db.c $(SRC_DIR)/books.c $(SRC_DIR)/users.c $(SRC_DIR)/borrow.c

# Object files
OBJS = $(BUILD_DIR)/main.o $(BUILD_DIR)/db.o $(BUILD_DIR)/books.o $(BUILD_DIR)/users.o $(BUILD_DIR)/borrow.o

# Target executable (Windows)
TARGET = $(BUILD_DIR)/library_manager.exe

# Default target
all: $(TARGET)

# Build the executable
$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET) $(LDFLAGS)
	@echo Build complete! Run with: $(TARGET)

# Compile main.c
$(BUILD_DIR)/main.o: main.c $(INC_DIR)/db.h $(INC_DIR)/books.h $(INC_DIR)/users.h $(INC_DIR)/borrow.h
	@if not exist $(BUILD_DIR) mkdir $(BUILD_DIR)
	$(CC) $(CFLAGS) -c main.c -o $(BUILD_DIR)/main.o

# Compile db.c
$(BUILD_DIR)/db.o: $(SRC_DIR)/db.c $(INC_DIR)/db.h
	@if not exist $(BUILD_DIR) mkdir $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $(SRC_DIR)/db.c -o $(BUILD_DIR)/db.o

# Compile books.c
$(BUILD_DIR)/books.o: $(SRC_DIR)/books.c $(INC_DIR)/books.h $(INC_DIR)/db.h
	@if not exist $(BUILD_DIR) mkdir $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $(SRC_DIR)/books.c -o $(BUILD_DIR)/books.o

# Compile users.c
$(BUILD_DIR)/users.o: $(SRC_DIR)/users.c $(INC_DIR)/users.h $(INC_DIR)/db.h
	@if not exist $(BUILD_DIR) mkdir $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $(SRC_DIR)/users.c -o $(BUILD_DIR)/users.o

# Compile borrow.c
$(BUILD_DIR)/borrow.o: $(SRC_DIR)/borrow.c $(INC_DIR)/borrow.h $(INC_DIR)/db.h $(INC_DIR)/books.h $(INC_DIR)/users.h
	@if not exist $(BUILD_DIR) mkdir $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $(SRC_DIR)/borrow.c -o $(BUILD_DIR)/borrow.o

# Clean build files
clean:
	@if exist $(BUILD_DIR)\*.o del $(BUILD_DIR)\*.o
	@if exist $(TARGET) del $(TARGET)
	@echo Clean complete!

# Clean and rebuild
rebuild: clean all

# Run the program
run: $(TARGET)
	$(TARGET)

.PHONY: all clean rebuild run
```

---

## Quick Test Commands

### Check if libpq is available:
```bash
# Linux/WSL
pkg-config --cflags --libs libpq

# MinGW
pacman -Qs postgresql

# Windows with PostgreSQL
dir "C:\Program Files\PostgreSQL\16\lib\libpq.lib"
```

### Build and run:
```bash
make clean
make
make run
```
