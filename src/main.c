#include <ncurses.h>
#include <string.h>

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

void init() {

    gProgramCTX.isRunning = 1;

    initscr();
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

void update() {
    char ch = (char)getch();

    switch (ch)
    {
    case 0x1b:
        gProgramCTX.isRunning = 0;
        break;
    case 0x08: {
        
    }
    default: {
        waddch(gProgramCTX.window.main, ch);
    } break;
    }

    return;
};

void render() {

    wprint_center(gProgramCTX.window.banner, 0, gProgramCTX.current_path);    

    wrefresh(gProgramCTX.window.banner);
    wrefresh(gProgramCTX.window.main);
    wrefresh(gProgramCTX.window.footer);
}

int main(int argc, const char** argv) {
    
    init();
    
    gProgramCTX.current_path = argv[0];
    render();
    
    while (gProgramCTX.isRunning)
    {
        update();
        render();
    }
    

    endwin();

    return 0;
}