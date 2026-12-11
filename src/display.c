#include "display.h"
#include "context.h"
#include <string.h>

void display_init() {

    gProgramCTX.isRunning = 1;
    
    initscr();
    keypad(stdscr, TRUE);
    cbreak();
    noecho();
    start_color();
    refresh();

    getmaxyx(stdscr, gProgramCTX.screenh, gProgramCTX.screenw);

    init_pair(BANNER_COLPAIR, COLOR_BLACK, COLOR_WHITE);
    init_pair(MAIN_COLPAIR, COLOR_WHITE, COLOR_BLACK);
    init_pair(FOOTER_COLPAIR, COLOR_BLACK, COLOR_WHITE);

    gProgramCTX.window.banner = newwin(1, gProgramCTX.screenw, 0, 0);
    gProgramCTX.window.main = newwin(gProgramCTX.screenh-2, gProgramCTX.screenw, 1, 0);
    gProgramCTX.window.footer = newwin(1, gProgramCTX.screenw, gProgramCTX.screenh-1, 0);

    wbkgd(gProgramCTX.window.banner, COLOR_PAIR(BANNER_COLPAIR));
    wbkgd(gProgramCTX.window.main, COLOR_PAIR(MAIN_COLPAIR));
    wbkgd(gProgramCTX.window.footer, COLOR_PAIR(FOOTER_COLPAIR));
}

void wprint_center(WINDOW* win, int y, const char* text) {
    int max_x;

    max_x = getmaxx(win);
    
    int x = (max_x - (int)strlen(text)) / 2;
    if (x < 0) {
        x = 0;
    }
    mvwprintw(win, y, x, "%s", text);
}

void get_curpos(int* y, int* x) {
    *y = 0;
    *x = 0;

    for (size_t i = 0; i < gProgramCTX.editor_cursor; i++) {
        if (gProgramCTX.editor_notepad[i] == '\n') {
            (*y)++;
            *x = 0;
        } else {
            (*x)++;
        }
    }
}

void render() {

    wprint_center(gProgramCTX.window.banner, 0, gProgramCTX.current_path);    
    


    wrefresh(gProgramCTX.window.banner);
    wrefresh(gProgramCTX.window.footer);

    werase(gProgramCTX.window.main);
    wprintw(gProgramCTX.window.main, "%s", gProgramCTX.editor_notepad);

    int cy, cx;
    get_curpos(&cy, &cx);

    wmove(gProgramCTX.window.main, cy, cx);

    wrefresh(gProgramCTX.window.main);

    return;
}