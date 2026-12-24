#ifndef GAME_H
#define GAME_H

typedef enum {
	MENU,
	PLAYING,
	SCORES,
	PREFERENCES,
	GAME_OVER,
	EXIT
} GameState;

typedef struct {
	GameState state;
	int best_scores[5];
	int speed; // 1..10
	int board_width;
	int board_height;

	int last_score;
	bool last_win;
} Game;

#endif
