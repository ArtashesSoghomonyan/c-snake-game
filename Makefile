all:
	gcc -Wall -Wextra -Werror main.c src/*.c -o snake -lncurses
