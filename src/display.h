#include <ncurses.h>

enum {
    BANNER_COLPAIR = 1,
    MAIN_COLPAIR,
    FOOTER_COLPAIR
};

struct {
    const char* title;
    const char* current_path;
    int screenw, screenh;
    int isRunning;

    FILE* current_file;

    struct {
        WINDOW* banner;
        WINDOW* main;
        WINDOW* footer;
    } window;
} gProgramCTX = {
    
};

void display_init();

void wprint_center(WINDOW* win, int y, const char* text);

void render();