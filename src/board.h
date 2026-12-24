#ifndef BOARD_H
#define BOARD_H

typedef struct {
	char **map;
	int width;
	int height;
} Board;

typedef struct {
	int x;
	int y;
} Point;

Board create_board(const int width, const int height);
void drop_board(Board *board);
void clear_board(Board *board);
char *board_as_str(const Board *board);

#endif
