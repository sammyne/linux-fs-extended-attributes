CC = gcc
CFLAGS = -Wall -Wextra -std=c11
TARGET = main

# Default target
all: $(TARGET)

# Compile the program
$(TARGET): main.c
	$(CC) $(CFLAGS) -o $(TARGET) main.c

# Run the program
run: $(TARGET)
	./$(TARGET)

# Clean build artifacts
clean:
	rm -f $(TARGET) hello-world.txt

.PHONY: all run clean
