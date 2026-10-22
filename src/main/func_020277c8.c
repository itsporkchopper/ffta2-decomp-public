#include "types.h"

typedef struct B { u8 type; u8 pad[0x1cf]; struct B *owner; struct B *next; struct B *prev; } B;
extern B *data_021289f0[4];
extern void func_02027768(B *n);

void func_020277c8(B *a)
{
    B *n;
    B *nx;
    u8 t;
    B **tab;
    if (a == 0) return;
    t = a->type;
    tab = data_021289f0;
    n = tab[t];
    goto test;
body:
    nx = n->next;
    if (n->owner == a) {
        if (n->prev == 0) {
            tab[t] = nx;
        } else {
            n->prev->next = nx;
        }
        if (n->next != 0) {
            n->next->prev = n->prev;
        }
        func_02027768(n);
    }
    n = nx;
test:
    if (n != 0) goto body;
}
