#ifndef PLAY_H
#define PLAY_H

#include "board.h"
#include "../game.h"
#include "snake.h"

void play(Game *game);
void cleanup(Board *board, Snake *snake);

#endif
