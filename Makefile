# -------------------- PROJECT SETTINGS --------------------
TARGET = a.out  # you can change to inverted_search if you want

# Source files
SRC = main.c \
      create.c \
      display.c \
      save.c \
      search.c \
      update.c \
      validate.c

# Object files
OBJ = $(SRC:.c=.o)

# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -g

# -------------------- DEFAULT RULE --------------------
all: $(TARGET)

# Build the final executable
$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(TARGET)

# Compile each .c into .o
%.o: %.c IS.h
	$(CC) $(CFLAGS) -c $< -o $@

# -------------------- CLEAN RULES --------------------
clean:
	rm -f $(OBJ)

mrproper: clean
	rm -f $(TARGET)

# -------------------- RUN PROGRAM --------------------
run: $(TARGET)
	./$(TARGET)
