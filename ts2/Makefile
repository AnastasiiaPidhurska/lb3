CC = gcc
CFLAGS = -Wall -Wextra -std=c11
TARGET = mini_shell

all: $(TARGET)

$(TARGET): main.c
	$(CC) $(CFLAGS) main.c -o $(TARGET)

run:
	./$(TARGET)

clean:
	rm -f $(TARGET)
