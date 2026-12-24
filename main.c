#include <ncurses.h>
#include <stdbool.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#include "src/board.h"
#include "src/fruit.h"
#include "src/snake.h"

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
		switch (key) {
			case 'q': game_over = true; break;
			case 'w':
			case KEY_UP:
				if (snake.direction != DOWN) snake.direction = UP;
				break;
			case 'a':
			case KEY_LEFT:
				if (snake.direction != RIGHT) snake.direction = LEFT;
				break;
			case 's': 
			case KEY_DOWN:
				if (snake.direction != UP) snake.direction = DOWN;
				break;
			case 'd':
			case KEY_RIGHT:
				if (snake.direction != LEFT) snake.direction = RIGHT;
				break;
		}
		
		move_snake(&board, &snake, &fruit);

		Point head = snake.body[0];

		// Checking if head hit the wall
		if (head.x < 0 || head.x >= board.width ||
			head.y < 0 || head.y >= board.height)
			game_over = true;
		// Checking if head hit the snake
		for (int i = snake.length - 1; i > 0; --i) {
			if (snake.body[i].x == head.x && snake.body[i].y == head.y)
				game_over = true;
		}
	}
	cleanup(&board, &snake);
	return 0;
}
