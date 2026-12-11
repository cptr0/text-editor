#include <ncurses.h>
#include "display.h"
#include "trie.h"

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

int main(int argc, const char** argv) {

    TrieNode SyntaxArray[1000] = {0}; // TODO: find smarter solution
    SyntaxArray[0].next = INVALIDTRIENODE;
    SyntaxArray[0].sibling = INVALIDTRIENODE;

    display_init();
    
    gProgramCTX.current_path = argv[0];

    while (gProgramCTX.isRunning)
    {
        render();
        update();
    }
    

    endwin();

    return 0;
}