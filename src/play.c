#include <ncurses.h>
#include <stdlib.h>

#include "board.h"
#include "play.h"
#include "snake.h"

void cleanup(Board *board, Snake *snake) {
	drop_snake(snake);
	drop_board(board);
}

void play(Game *game) {
    Board board = create_board(game->board_height, game->board_width);
	Snake snake = create_snake(&board);
	Fruit fruit = create_fruit(&board, &snake);
    timeout(770 - (game->speed * 70));

	while (game->state == PLAYING) {
		clear();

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
		if (snake_died(&board, &snake)) {
			game->state = GAME_OVER;
			game->last_score = snake.length;
			game->last_win = (snake.length == board.width * board.height) ? true : false;
		}
	}
	cleanup(&board, &snake);
}
