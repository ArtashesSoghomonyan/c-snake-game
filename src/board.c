#include <stdlib.h>
#include "board.h"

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
