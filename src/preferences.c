#include <ncurses.h>

#include "preferences.h"

void preferences(Game *game) {
    char *options[] = {"Speed", "Width", "Height", "Back"};
    int active_option = 0;

    while (game->state == PREFERENCES) {
        printw("Game Preferences\n");
        for (int i = 0; i < 4; i++) {
            if (i == 3) {
                printw("%s%s\n", active_option == i ? "> " : "", options[i]);
                continue;
            }

            int value;
            if (i == 0) value = game->speed;
            else if (i == 1) value = game->board_width;
            else if (i == 2) value = game->board_height;
            if (active_option == i) 
                printw("> %s: %d\n", options[i], value);
            else
                printw("%s: %d\n", options[i], value);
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
            case 'a':
            case KEY_LEFT:
                if (active_option == 0) {
                    if (game->speed > 1) game->speed--;
                } else if (active_option == 1) {
                    if (game->board_width > 6) game->board_width--;
                } else if (active_option == 2) {
                    if (game->board_height > 6) game->board_height--;
                }
                break;
            case 'd':
            case KEY_RIGHT:
                if (active_option == 0) {
                    if (game->speed < 10) game->speed++;
                } else if (active_option == 1) {
                    if (game->board_width < 40) game->board_width++;
                } else if (active_option == 2) {
                    if (game->board_height < 40) game->board_height++;
                }
                break;
            case '\n':
            case '\r':
            case KEY_ENTER:
                if (active_option == 3)
                    game->state = MENU;
                break;
            default:
                break;
        }
        clear();
        refresh();
    }
}
