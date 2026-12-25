#ifndef MENU_UI_H
#define MENU_UI_H

#include "../game.h"

typedef enum {
    OPTION_ACTION,
    OPTION_NUMBER_RANGE,
} OptionType;

typedef struct {
    int min;
    int max;
    int *value;
} NumberRange;

typedef struct {
    char label[50];
    OptionType type;
    union {
        GameState next_state;
        NumberRange number_range;
    } data;
} MenuOption;

typedef struct {
    MenuOption *options;
    int length;
    int active;
} MenuUI;

void display_menu(MenuUI *menu);
void handle_menu_key(MenuUI *menu, Game *game, int key);

#endif
