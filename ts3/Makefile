CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -O2

all: parent child

parent: parent.c
	$(CC) $(CFLAGS) parent.c -o parent

child: child.c
	$(CC) $(CFLAGS) child.c -o child

run: all
	@echo "Example run with N=200 (<=255):"
	./parent ./child 200

clean:
	rm -f parent child
