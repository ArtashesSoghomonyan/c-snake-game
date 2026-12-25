#include <ncurses.h>

#include "menu_ui.h"
#include "preferences.h"

void preferences(Game *game) {
    MenuOption options[] = {
        {
            .label = "Speed",
            .type = OPTION_NUMBER_RANGE,
            .data = { .number_range = { .min = 1, .max = 10, .value = &game->speed } }
        },
        {
            .label = "Width",
            .type = OPTION_NUMBER_RANGE,
            .data = { .number_range = { .min = 6, .max = 40, .value = &game->board_width } }
        },
        {
            .label = "Height",
            .type = OPTION_NUMBER_RANGE,
            .data = { .number_range = { .min = 6, .max = 40, .value = &game->board_height } }
        },
        {
            .label = "Back",
            .type = OPTION_ACTION,
            .data = { .next_state = MENU }
        }
    };

    MenuUI ui = {options, 4, 0};

    while (game->state == PREFERENCES) {
        clear();
        display_menu(&ui);
        refresh();

        int key = getch();
        handle_menu_key(&ui, game, key);
    }
}
