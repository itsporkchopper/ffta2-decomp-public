#include "types.h"

typedef struct N {
    struct N *next;
    struct N *prev;
} N;

s32 List_ContainsNode(N *listHead, N *node)
{
    N *p;
    if (listHead == 0) {
        return 0;
    }
    p = listHead;
    while (p != 0) {
        if (p == node) {
            return 1;
        }
        p = p->next;
    }
    p = listHead->prev;
    while (p != 0) {
        if (p == node) {
            return 1;
        }
        p = p->prev;
    }
    return 0;
}
