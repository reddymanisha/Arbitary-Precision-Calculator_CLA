# Compiler to use
CC = gcc

# Compiler flags
CFLAGS = -Wall

# Name of the final executable
TARGET = apc

# Source files for the project
SRC = main.c addition.c subtraction.c multiplication.c division.c \
      digitToList.c compareList.c insertOperations.c deleteList.c printList.c

# Object files generated from source files
OBJ = main.o addition.o subtraction.o multiplication.o division.o \
      digitToList.o compareList.o insertOperations.o deleteList.o printList.o

# Default target: build the executable
all: $(TARGET)

# Link all object files to create the final executable
$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $(TARGET)

# Compile each .c file into a .o file
%.o: %.c apc.h
	$(CC) $(CFLAGS) -c $<

# Clean target: removes all object files and the executable
clean:
	rm -f $(OBJ) $(TARGET)

# Declares 'all' and 'clean' as phony targets (not actual files)
.PHONY: all clean