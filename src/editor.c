#include "editor.h"
#include <stdlib.h>
#include "context.h"
#include <string.h>

#define CURSOR_POS_X(cell) ( (cell) % (gProgramCTX.screenw) )
#define CURSOR_POS_Y(cell) ( (cell) / (gProgramCTX.screenw) )

void editor_init(size_t size) {
    gProgramCTX.editor_capacity = size*2;
    gProgramCTX.editor_size = size;
    gProgramCTX.editor_notepad = (char*)malloc(gProgramCTX.editor_capacity*sizeof(char));
    gProgramCTX.editor_textlen = 0;
    gProgramCTX.editor_cursor = 0;
    return;
}

void editor_backspace(void) {
    size_t cursor = gProgramCTX.editor_cursor;
    size_t len = gProgramCTX.editor_textlen;

    if (cursor == 0 || len == 0)
        return;

    memmove( &gProgramCTX.editor_notepad[cursor - 1], &gProgramCTX.editor_notepad[cursor], len - cursor + 1 );

    gProgramCTX.editor_cursor--;
    gProgramCTX.editor_textlen--;
}

void editor_insert_char(char ch) {
    size_t cursor = gProgramCTX.editor_cursor;
    size_t len = gProgramCTX.editor_textlen;

    if (len >= gProgramCTX.editor_capacity)
        return;

    memmove(&gProgramCTX.editor_notepad[cursor + 1], &gProgramCTX.editor_notepad[cursor], len - cursor + 1 );

    gProgramCTX.editor_notepad[cursor] = ch;

    gProgramCTX.editor_cursor++;
    gProgramCTX.editor_textlen++;
}

void editor_copy() {
    return;
}

void editor_paste() {
    return;
}

void editor_cur_moveup() {
    if (gProgramCTX.editor_cursor < gProgramCTX.screenw)
        return;

    gProgramCTX.editor_cursor -= gProgramCTX.screenw;
}

void editor_cur_movedown() {
    uint32_t next = gProgramCTX.editor_cursor + gProgramCTX.screenw;

    if (next > gProgramCTX.editor_textlen) {
        return;
    }

    gProgramCTX.editor_cursor = next;
}

void editor_cur_moveright() {
    if (gProgramCTX.editor_cursor >= gProgramCTX.editor_textlen)
        return;

    gProgramCTX.editor_cursor++;
}

void editor_cur_moveleft() {
    if (gProgramCTX.editor_cursor == 0)
        return;

    gProgramCTX.editor_cursor--;
}

void editor_close() {
    if (gProgramCTX.editor_notepad != NULL)
        free(gProgramCTX.editor_notepad);
    
    return;
}