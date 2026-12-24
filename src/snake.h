#ifndef SNAKE_H
#define SNAKE_H

#include "board.h"
#include "fruit.h"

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

Snake create_snake(Board *board);
void drop_snake(Snake *snake);
void move_snake(Board *board, Snake *snake, Fruit *fruit);
void draw_snake(Board *board, Snake *snake);
void change_snake_direction(Snake *snake, int key);
bool snake_died(Board *board, Snake *snake);

#endif
