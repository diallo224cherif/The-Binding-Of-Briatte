CC = gcc
CFLAGS = -Wall -Wextra -Iinclude
TARGET = bin/room_editor
SRC = src/main_cli.c src/room.c
OBJ = $(SRC:.c=.o)

$(TARGET): $(OBJ)
	mkdir -p bin
	$(CC) $(OBJ) -o $(TARGET)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(TARGET)

run: $(TARGET)
	./$(TARGET)

.PHONY: clean run