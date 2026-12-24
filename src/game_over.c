#include <ncurses.h>

#include "game_over.h"

void game_over(Game *game) {
    char *options[] = {"Play Again", "Back To Menu", "Exit"};
    int active_option = 0;
    
    while (game->state == GAME_OVER) {
        printw("GAME OVER.\n");
        if (game->last_win) {
            printw("CONGRATULATIONS. YOU WON!");
        }
        printw("SCORE: %d\n", game->last_score);
        for (int i = 0; i < 3; ++i) {
            if (active_option == i)
                printw("> %s\n", options[i]);
            else
                printw("%s\n", options[i]);
        }
        int key = getch();
        switch (key) {
            case 'w':
            case KEY_UP:
                if (active_option > 0) active_option--;
                break;
            case 's':
            case KEY_DOWN:
                if (active_option < 3) active_option++;
                break;
            case '\n':
            case '\r': 
            case KEY_ENTER:
                if (active_option == 0) {
                    game->state = PLAYING;
                } else if (active_option == 1) {
                    game->state = MENU;
                } else if (active_option == 2) {
                    game->state = EXIT;
                }
                break;
            default:
                break;
        }
        clear();
        refresh();
    }
}
