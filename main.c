#include <ncurses.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

typedef struct {
	char **map;
	int width;
	int height;
} Board;

typedef struct {
	int x;
	int y;
} Point;

typedef enum {
	UP,
	DOWN,
	LEFT,
	RIGHT,
} Direction;

typedef struct {
	Point *body;
	int length;
	Direction direction;
} Snake;

typedef Point Fruit;

Snake create_snake(Board *board) {
	Point *body = malloc(board->width * board->height * sizeof(Point));
	Snake NULL_snake = {NULL, 0, UP};
	if (!body)
		return NULL_snake;
	Point head = {board->width / 2, board->height / 2};
	Snake result = {body, 1, DOWN};
	result.body[0] = head;
	return result;
}

Board create_board(const int width, const int height) {
	char **map = malloc((height + 1) * sizeof(char *));
	Board NULL_board = {NULL, 0, 0};
	if (!map)
		return NULL_board;
	for (int i = 0; i < height; ++i) {
		map[i] = malloc((width + 1) * sizeof(char));
		if (!map[i]) {
			for (int k = i; k >= 0; --k) {
				free(map[k]);
			}
			free(map);
			return NULL_board;
		}
		for (int j = 0; j < width; j++) {
			map[i][j] = ' ';
		}
		map[i][width] = '\0';
	}
	map[height] = NULL;

	Board result = {map, width, height};
	return result;
}

void drop_board(Board *board) {
	if (!board || !board->map)
		return;
	for (int i = 0; i < board->height; ++i) {
		free(board->map[i]);
	}
	free(board->map);
	board->map = NULL;
	board->width = 0;
	board->height = 0;
}

void drop_snake(Snake *snake) {
	if (!snake)
		return;
	free(snake->body);
	snake->body = NULL;
	snake->length = 0;
}

bool is_snake_at(const Snake *snake, const Fruit *fruit) {
	for (int i = 0; i < snake->length; ++i) {
		if (snake->body[i].x == fruit->x && snake->body[i].y == fruit->y)
			return true;
	}
	return false;
}

Fruit create_fruit(const Board *board, const Snake *snake) {
	Fruit fruit;
	do {
		fruit.x = rand() % board->width;
        fruit.y = rand() % board->height;
	} while (is_snake_at(snake, &fruit));
	return fruit;
}

void draw_fruit(Board *board, Fruit *fruit) {
	board->map[fruit->y][fruit->x] = '*';
}

void move_snake(Board *board, Snake *snake, Fruit *fruit) {
	Point old_tail = snake->body[snake->length - 1];

	for (int i = snake->length - 1; i > 0; --i) {
		snake->body[i] = snake->body[i - 1];
	}

	switch (snake->direction) {
		case UP:
			snake->body[0].y--;
			break;
		case LEFT:
			snake->body[0].x--;
			break;
		case DOWN:
			snake->body[0].y++;
			break;
		case RIGHT:
			snake->body[0].x++;
			break;
	}

	if (snake->body[0].x == fruit->x && snake->body[0].y == fruit->y) {
		snake->length++;
		snake->body[snake->length - 1] = old_tail;
		*fruit = create_fruit(board, snake);
	}
}

void draw_snake(Board *board, Snake *snake) {
	for (int i = 0; i < snake->length; ++i) {
		Point p = snake->body[i];
		board->map[p.y][p.x] = (i == 0) ? '@' : 'o';
	}
}

void clear_board(Board *board) {
    for (int y = 0; y < board->height; ++y) {
        for (int x = 0; x < board->width; ++x) {
            board->map[y][x] = ' ';
        }
    }
}

char *board_as_str(const Board *board) {
	char *result = malloc((3 + board->width) * (2 + board->height) + 1);
	int idx = 0;
	if (!result)
		return NULL;
	for (int i = 0; i <= board->width + 1; ++i) {
		result[idx++] = '#';
	}
	result[idx++] = '\n';
	for (int i = 0; i < board->height; ++i) {
		result[idx++] = '#';
		for (int j = 0; j < board->width; ++j) {
			result[idx++] = board->map[i][j];
		}
		result[idx++] = '#';
		result[idx++] = '\n';
	}
	for (int i = 0; i <= board->width + 1; ++i) {
		result[idx++] = '#';
	}
	result[idx++] = '\n';
	result[idx++] = '\0';
	return result;
}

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
			case 'q': break;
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
