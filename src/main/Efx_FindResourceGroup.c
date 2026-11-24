#include "types.h"

typedef struct A { u8 type; u8 pad1; u16 pad2; u16 id; u16 pad3; struct A *next; } A;
extern A *gEfxResourceGroupsByType[4];

A *Efx_FindResourceGroup(A *a)
{
    A *n;
    if (a == 0) return 0;
    n = gEfxResourceGroupsByType[a->type];
    if (n != 0) {
        goto test;
body:
        if (n->id == a->id) return n;
        n = n->next;
test:
        if (n != 0) goto body;
    }
    return 0;
}
