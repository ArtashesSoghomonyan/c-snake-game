#include <ncurses.h>

#include "menu.h"

void menu(Game *game) {
    char *options[] = {"Play", "Preferences", "Scores", "Exit"};
    int active_option = 0;

    while (game->state == MENU) {
        for (int i = 0; i < 4; ++i) {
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
                    game->state = PREFERENCES;
                } else if (active_option == 2) {
                    game->state = SCORES;
                } else if (active_option == 3) {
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
