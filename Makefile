all:
	gcc -Wall -Wextra -Werror -std=c23 main.c src/**/*.c -o snake -lncurses
