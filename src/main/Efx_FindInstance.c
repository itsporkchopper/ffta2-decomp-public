#include "types.h"

typedef struct B { u8 type; u8 pad1; u16 pad2; u16 id; u16 id2; u8 pad[0x1cc]; struct B *next; } B;
extern B *gEfxInstancesByType[4];

B *Efx_FindInstance(B *a)
{
    B *n;
    u16 id;
    if (a == 0) return 0;
    id = a->id;
    n = gEfxInstancesByType[a->type];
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
