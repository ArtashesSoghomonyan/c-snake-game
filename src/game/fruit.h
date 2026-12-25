#ifndef FRUIT_H
#define FRUIT_H

#include <stdbool.h>
#include "board.h"

typedef struct Snake Snake;

typedef Point Fruit;

bool is_snake_at(const Snake *snake, const Fruit *fruit);
Fruit create_fruit(const Board *board, const Snake *snake);
void draw_fruit(Board *board, Fruit *fruit);

#endif
