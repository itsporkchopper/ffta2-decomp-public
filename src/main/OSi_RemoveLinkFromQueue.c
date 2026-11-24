#include "types.h"

typedef struct T {
    u8 pad0[0x78];
    u32 f78;
    struct T *prev;
    struct T *next;
} T;

typedef struct { T *head; T *tail; } L;

T *OSi_RemoveLinkFromQueue(L *l)
{
    T *t = l->head;
    T *n;

    if (t != 0) {
        n = t->next;
        l->head = n;
        if (n != 0) {
            n->prev = 0;
        } else {
            l->tail = 0;
            t->f78 = 0;
        }
    }
    return t;
}
