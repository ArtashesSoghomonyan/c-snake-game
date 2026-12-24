#include <stdlib.h>
#include <stdbool.h>

#include "fruit.h"
#include "board.h"
#include "snake.h"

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
