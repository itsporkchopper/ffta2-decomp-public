#include "types.h"

typedef struct B { u8 type; u8 pad1; u16 pad2; u16 id; u16 id2; u8 pad[0x1cc]; struct B *next; } B;
extern B *data_021289f0[4];

B *func_0202787c(B *a)
{
    B *n;
    u16 id;
    if (a == 0) return 0;
    id = a->id;
    n = data_021289f0[a->type];
    if (n != 0) {
        goto test;
body:
        if (n->id == id && n->id2 == a->id2) return n;
        n = n->next;
test:
        if (n != 0) goto body;
    }
    return 0;
}
