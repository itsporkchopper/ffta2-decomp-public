#include "types.h"

typedef struct N {
    struct N *next;
    struct N *prev;
} N;

s32 List_ContainsNode(N *a, N *b)
{
    N *p;
    if (a == 0) {
        return 0;
    }
    p = a;
    while (p != 0) {
        if (p == b) {
            return 1;
        }
        p = p->next;
    }
    p = a->prev;
    while (p != 0) {
        if (p == b) {
            return 1;
        }
        p = p->prev;
    }
    return 0;
}
