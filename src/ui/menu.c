#include <ncurses.h>

#include "menu.h"
#include "menu_ui.h"

void menu(Game *game) {
    MenuOption options[] = {
        {
            .label = "Play",
            .type = OPTION_ACTION,
            .data = { .next_state = PLAYING }
        },
        {
            .label = "Preferences",
            .type = OPTION_ACTION,
            .data = { .next_state = PREFERENCES }
        },
        {
            .label = "Scores",
            .type = OPTION_ACTION,
            .data = { .next_state = SCORES }
        },
        {
            .label = "Exit",
            .type = OPTION_ACTION,
            .data = { .next_state = EXIT }
        }
    };

    MenuUI ui = {options, 4, 0};

    while (game->state == MENU) {
        clear();
        display_menu(&ui);
        refresh();

        int key = getch();
        handle_menu_key(&ui, game, key);
    }
}
