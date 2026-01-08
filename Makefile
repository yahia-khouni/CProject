# Hospital Management System - Makefile
# Simplified Version

CC = gcc
CFLAGS = -Wall -Wextra -g -Iinclude

# Directories
SRC_DIR = src
INC_DIR = include
OBJ_DIR = obj
BIN_DIR = bin

# Source files
SOURCES = $(SRC_DIR)/main.c \
          $(SRC_DIR)/hospital.c \
          $(SRC_DIR)/patient.c \
          $(SRC_DIR)/doctor.c \
          $(SRC_DIR)/appointment.c

# Object files
OBJECTS = $(OBJ_DIR)/main.o \
          $(OBJ_DIR)/hospital.o \
          $(OBJ_DIR)/patient.o \
          $(OBJ_DIR)/doctor.o \
          $(OBJ_DIR)/appointment.o

# Target
TARGET = $(BIN_DIR)/hospital

# Default target
all: directories $(TARGET)

# Create directories
directories:
	@if not exist $(OBJ_DIR) mkdir $(OBJ_DIR)
	@if not exist $(BIN_DIR) mkdir $(BIN_DIR)

# Link
$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $(TARGET)

# Compile
$(OBJ_DIR)/main.o: $(SRC_DIR)/main.c
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/hospital.o: $(SRC_DIR)/hospital.c
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/patient.o: $(SRC_DIR)/patient.c
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/doctor.o: $(SRC_DIR)/doctor.c
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/appointment.o: $(SRC_DIR)/appointment.c
	$(CC) $(CFLAGS) -c $< -o $@

# Clean
clean:
	@if exist $(OBJ_DIR) rmdir /s /q $(OBJ_DIR)
	@if exist $(BIN_DIR) rmdir /s /q $(BIN_DIR)

# Rebuild
rebuild: clean all

# Run
run: all
	$(TARGET)

.PHONY: all clean rebuild run directories
