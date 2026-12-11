#include "trie.h"

#define ENDNODE_EXISTS_CHECK(flag) ((flag) & ENDNODE_EXISTS_MASK)

#define ENDNODE_GET_TYPE(flag) (((flag) & ENDNODE_TYPE_MASK) >> 1)

#define ENDNODE_SET_TYPE(flag, type) (((flag) & ENDNODE_EXISTS_MASK) | ((type) << 1))

// return node index
TrieResult TrieLookup(const TrieNode node[], const char* text) {

    uint32_t current = 0;
    int lastMatch = -1;

    for (size_t i = 0; text[i] != '\0'; i++) {

        uint32_t child = node[current].next;

        while (child != INVALIDTRIENODE) {
            if (node[child].ch == text[i])
                break;

            child = node[child].sibling;
        }

        if (child == INVALIDTRIENODE)
            break;

        current = child;
        lastMatch = (int)i;
    }

    TrieResult result = {
        .nodeIndex = current,
        .lastIndex = lastMatch,
        .flag = node[current].flag,
        .found = (
            text[lastMatch + 1] == '\0' &&
            ENDNODE_EXISTS_CHECK(node[current].flag)
        )
    };

    return result;
}

void TrieAdd(TrieNode node[], uint32_t* nodeCounter, const char* text, uint8_t type) {
    TrieResult result = TrieLookup(node, text);

    if (result.found)
        return;

    uint32_t current = result.nodeIndex;

    for (size_t i = result.lastIndex + 1; text[i] != '\0'; i++) {

        uint32_t newNode = (*nodeCounter)++;

        node[newNode].ch = text[i];
        node[newNode].next = INVALIDTRIENODE;
        node[newNode].sibling = INVALIDTRIENODE;
        node[newNode].flag = 0;

        uint32_t child = node[current].next;

        if (child == INVALIDTRIENODE) {
            node[current].next = newNode;
        } else {
            while (node[child].sibling != INVALIDTRIENODE)
                child = node[child].sibling;

            node[child].sibling = newNode;
        }

        current = newNode;
    }

    node[current].flag = ENDNODE_SET_TYPE(ENDNODE_EXISTS_MASK, type);
}