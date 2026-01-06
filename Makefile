# Hospital/Clinic Appointment & Patient Records System
# Makefile for Windows (MinGW) and Linux

CC = gcc
CFLAGS = -Wall -Wextra -g -I$(INCDIR)
LDFLAGS = 

SRCDIR = src
INCDIR = include
OBJDIR = obj
BINDIR = bin

# Source files
SOURCES = $(SRCDIR)/main.c \
          $(SRCDIR)/utils.c \
          $(SRCDIR)/file_io.c \
          $(SRCDIR)/patient.c \
          $(SRCDIR)/doctor.c \
          $(SRCDIR)/appointment.c \
          $(SRCDIR)/visit.c \
          $(SRCDIR)/schedule.c \
          $(SRCDIR)/queue.c \
          $(SRCDIR)/reports.c \
          $(SRCDIR)/menu.c

# Object files
OBJECTS = $(SOURCES:$(SRCDIR)/%.c=$(OBJDIR)/%.o)

# Executable name
ifeq ($(OS),Windows_NT)
    TARGET = $(BINDIR)/hospital.exe
    MKDIR = if not exist $(subst /,\,$1) mkdir $(subst /,\,$1)
    RM = del /Q /F
    RMDIR = rmdir /S /Q
else
    TARGET = $(BINDIR)/hospital
    MKDIR = mkdir -p $1
    RM = rm -f
    RMDIR = rm -rf
endif

# Default target
all: directories $(TARGET)

# Create necessary directories
directories:
ifeq ($(OS),Windows_NT)
	@if not exist $(OBJDIR) mkdir $(OBJDIR)
	@if not exist $(BINDIR) mkdir $(BINDIR)
	@if not exist data\hospital_data\schedules mkdir data\hospital_data\schedules
	@if not exist data\hospital_data\reports mkdir data\hospital_data\reports
else
	@mkdir -p $(OBJDIR)
	@mkdir -p $(BINDIR)
	@mkdir -p data/hospital_data/schedules
	@mkdir -p data/hospital_data/reports
endif

# Link object files
$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $@ $(LDFLAGS)
	@echo Build complete: $@

# Compile source files
$(OBJDIR)/%.o: $(SRCDIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

# Clean build files
clean:
ifeq ($(OS),Windows_NT)
	@if exist $(OBJDIR) $(RMDIR) $(OBJDIR)
	@if exist $(BINDIR) $(RMDIR) $(BINDIR)
else
	$(RMDIR) $(OBJDIR) $(BINDIR)
endif
	@echo Clean complete

# Rebuild
rebuild: clean all

# Run the program
run: all
	$(TARGET)

# Debug build
debug: CFLAGS += -DDEBUG
debug: all

.PHONY: all clean rebuild run debug directories
