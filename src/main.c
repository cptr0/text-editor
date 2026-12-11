#include <ncurses.h>
#include "display.h"
#include "trie.h"
#include "context.h"
#include "editor.h"

void update() {
    int ch = getch();

    switch (ch)
    {
    case 0x1B:
        gProgramCTX.isRunning = 0;
        break;
    case KEY_BACKSPACE:
    case 0x7F:
    case 0x08: {
        editor_backspace();
    } break;
    
    case KEY_UP:    editor_cur_moveup();    break;
    case KEY_DOWN:  editor_cur_movedown();  break;
    case KEY_RIGHT: editor_cur_moveright(); break;
    case KEY_LEFT:  editor_cur_moveleft();  break;

    default: {
        editor_insert_char((char)ch);
    } break;
    }

    return;
};

int main(int argc, const char** argv) {

    TrieNode SyntaxArray[1000] = {0}; // TODO: find smarter solution
    SyntaxArray[0].next = INVALIDTRIENODE;
    SyntaxArray[0].sibling = INVALIDTRIENODE;

    editor_init(500); // TODO: add remalloc
    display_init();
    
    gProgramCTX.current_path = argv[0];

    while (gProgramCTX.isRunning)
    {
        render();
        update();
    }
    
    editor_close();
    endwin();

    return 0;
}