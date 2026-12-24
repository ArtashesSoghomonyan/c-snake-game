#include <ncurses.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#include "src/board.h"
#include "src/fruit.h"
#include "src/snake.h"

typedef enum {
	Menu,
	Game,
	GameOver,
} GameState;

void cleanup(Board *board, Snake *snake) {
	drop_snake(snake);
	drop_board(board);
	endwin();
}

int main() {
	Board board = create_board(20, 10);
	Snake snake = create_snake(&board);
	Fruit fruit = create_fruit(&board, &snake);
	bool game_over = false;

	srand(time(NULL));
	initscr();
	keypad(stdscr, TRUE);
	noecho();
	timeout(300);

	while (true) {
		clear();

		if (game_over)
			break;

		clear_board(&board);
		draw_snake(&board, &snake);
		draw_fruit(&board, &fruit);
		char *str = board_as_str(&board);
		if (!str)
			break;
		printw("%s", str);
		free(str);
		refresh();

		int key = getch();
		change_snake_direction(&snake, key);
		move_snake(&board, &snake, &fruit);
		if (snake_died(&board, &snake))
			game_over = true;
	}
	cleanup(&board, &snake);
	return 0;
}
