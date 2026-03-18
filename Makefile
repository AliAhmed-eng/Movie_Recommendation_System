# Makefile for Movie Streaming System
# DSA Semester Project

# Compiler
CXX = g++

# Compiler flags
CXXFLAGS = -std=c++11 -Wall

# SFML libraries
LIBS = -lsfml-graphics -lsfml-window -lsfml-system

# Target executable
TARGET = MovieSystem

# Source file
SRC = MovieStreamingSystem.cpp

# Default target
all: $(TARGET)

# Compile the program
$(TARGET): $(SRC)
	@echo "Compiling Movie Streaming System..."
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET) $(LIBS)
	@echo "Compilation successful! Run with: ./$(TARGET)"

# Clean build files
clean:
	@echo "Cleaning build files..."
	rm -f $(TARGET)
	@echo "Clean complete!"

# Run the program
run: $(TARGET)
	@echo "Running Movie Streaming System..."
	./$(TARGET)

# Help message
help:
	@echo "Movie Streaming System - Makefile Commands"
	@echo "==========================================="
	@echo "make         - Compile the project"
	@echo "make run     - Compile and run the project"
	@echo "make clean   - Remove compiled files"
	@echo "make help    - Show this help message"

# Phony targets
.PHONY: all clean run help
