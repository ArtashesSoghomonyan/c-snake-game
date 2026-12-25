#include <ncurses.h>
#include <stdlib.h>
#include <time.h>

#include "src/game.h"
#include "src/ui/game_over.h"
#include "src/ui/menu.h"
#include "src/game/play.h"
#include "src/ui/preferences.h"

int main() {
	Game game = {MENU, {}, 4, 10, 20, 0, false};

	srand(time(NULL));
	initscr();
	keypad(stdscr, TRUE);
	noecho();

	while (game.state != EXIT) {
		switch (game.state) {
			case MENU: menu(&game); break;
			case PLAYING: play(&game); break;
			case SCORES: ; break;
			case PREFERENCES: preferences(&game); break;
			case GAME_OVER: game_over(&game); break;
			default: break;
		}
	}
	
	endwin();
	return 0;
}
