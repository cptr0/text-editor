#pragma once
#include <stdint.h>
#include <string.h>

#define INVALIDTRIENODE UINT32_MAX

#define ENDNODE_TYPE_MASK 0xFE
#define ENDNODE_EXISTS_MASK 1

enum {
    ENDNODE_COMMON, // word func hello world
    ENDNODE_LONG,
    ENDNODE_INT,
    ENDNODE_SHORT,
    ENDNODE_CHAR,
    ENDNODE_CONST,
    ENDNODE_FLOAT,
    ENDNODE_DOUBLE,
    ENDNODE_IF,
    ENDNODE_ELSE,
    ENDNODE_RETURN
};

typedef struct {
    uint32_t sibling;
    uint32_t next;
    char ch;
    uint8_t flag;
} TrieNode;

typedef struct {
    uint32_t nodeIndex;
    int lastIndex;
    uint8_t flag;
    uint8_t found;
} TrieResult;

// return node index
TrieResult TrieLookup(const TrieNode node[], const char* text);

void TrieAdd(TrieNode node[], uint32_t* nodeCounter, const char* text, uint8_t type);