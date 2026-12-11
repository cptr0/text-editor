#pragma once
#include <ncurses.h>

typedef struct {
    const char* title;
    const char* current_path;
    int screenw, screenh;
    int isRunning;

    FILE* current_file;

    size_t editor_capacity;
    size_t editor_size;
    size_t editor_textlen;
    uint32_t editor_cursor;

    char* editor_notepad;

    struct {
        WINDOW* banner;
        WINDOW* main;
        WINDOW* footer;
    } window;
} ProgramContext;

extern ProgramContext gProgramCTX;