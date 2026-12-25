#include <ncurses.h>

#include "game_over.h"
#include "menu_ui.h"

void game_over(Game *game) {
    MenuOption options[] = {
        {
            .label = "Play Again",
            .type = OPTION_ACTION,
            .data = { .next_state = PLAYING }
        },
        {
            .label = "Back To Menu",
            .type = OPTION_ACTION,
            .data = { .next_state = MENU }
        },
        {
            .label = "Exit",
            .type = OPTION_ACTION,
            .data = { .next_state = EXIT }
        }
    };

    MenuUI ui = {options, 3, 0};

    while (game->state == GAME_OVER) {
        clear();
        display_menu(&ui);
        refresh();

        int key = getch();
        handle_menu_key(&ui, game, key);
    }
}
