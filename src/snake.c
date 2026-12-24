#include <ncurses.h>
#include <stdlib.h>

#include "board.h"
#include "fruit.h"
#include "snake.h"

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

void drop_snake(Snake *snake) {
	if (!snake)
		return;
	free(snake->body);
	snake->body = NULL;
	snake->length = 0;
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
		beep();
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

void change_snake_direction(Snake *snake, int key) {
	switch (key) {
		case 'w':
		case KEY_UP:
			if (snake->direction != DOWN) snake->direction = UP;
			break;
		case 'a':
		case KEY_LEFT:
			if (snake->direction != RIGHT) snake->direction = LEFT;
			break;
		case 's': 
		case KEY_DOWN:
			if (snake->direction != UP) snake->direction = DOWN;
			break;
		case 'd':
		case KEY_RIGHT:
			if (snake->direction != LEFT) snake->direction = RIGHT;
			break;
	}
}

bool snake_died(Board *board, Snake *snake) {
	Point head = snake->body[0];

	// Checking if head hit the wall
	if (head.x < 0 || head.x >= board->width ||
		head.y < 0 || head.y >= board->height)
		return true;
	// Checking if head hit the snake
	for (int i = snake->length - 1; i > 0; --i) {
		if (snake->body[i].x == head.x && snake->body[i].y == head.y)
			return true;
	}
	return false;
}
