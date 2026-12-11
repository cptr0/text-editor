#pragma once
#include <stddef.h>

void editor_init(size_t capacity);

void editor_insert_char(char ch);

void editor_backspace();

void editor_copy();

void editor_paste();

void editor_close();

void editor_cur_moveup();      
void editor_cur_movedown();  
void editor_cur_moveright();
void editor_cur_moveleft();