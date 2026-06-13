CFLAGS=-Wall -Wextra -I/opt/homebrew/Cellar/raylib/5.5/include -L/opt/homebrew/Cellar/raylib/5.5/lib -lraylib

main: main.c
	clang $(CFLAGS) main.c -o main
