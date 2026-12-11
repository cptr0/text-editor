#pragma once
#include <ncurses.h>

enum {
    BANNER_COLPAIR = 1,
    MAIN_COLPAIR,
    FOOTER_COLPAIR
};



void display_init();

void wprint_center(WINDOW* win, int y, const char* text);

void render();