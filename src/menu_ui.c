#include <ncurses.h>

#include "menu_ui.h"

void display_menu(MenuUI *menu) {
    for (int i = 0; i < menu->length; ++i) {
        switch (menu->options[i].type) {
            case OPTION_ACTION:
                printw("%s%s\n", (menu->active == i) ? "> " : "", menu->options[i].label);
                break;
            case OPTION_NUMBER_RANGE:
                printw("%s%s: %d\n", (menu->active == i) ? "> " : "", menu->options[i].label, *menu->options[i].data.number_range.value);
                break;
        }
    }
}

void handle_menu_key(MenuUI *menu, Game *game, int key) {
    switch (key) {
        case 'w':
        case KEY_UP:
            if (menu->active > 0) menu->active--;
            break;
        case 's':
        case KEY_DOWN:
            if (menu->active < menu->length - 1) menu->active++;
            break;
        case 'a':
        case KEY_LEFT:
            if (menu->options[menu->active].type == OPTION_NUMBER_RANGE &&
                *menu->options[menu->active].data.number_range.value > menu->options[menu->active].data.number_range.min)
                (*menu->options[menu->active].data.number_range.value)--;
            break;
        case 'd':
        case KEY_RIGHT:
            if (menu->options[menu->active].type == OPTION_NUMBER_RANGE &&
                *menu->options[menu->active].data.number_range.value < menu->options[menu->active].data.number_range.max)
                (*menu->options[menu->active].data.number_range.value)++;
            break;
        case '\n':
        case '\r':
        case KEY_ENTER:
            if (menu->options[menu->active].type == OPTION_ACTION)
                game->state = menu->options[menu->active].data.next_state;
            break;
        default: break;
    }
}
