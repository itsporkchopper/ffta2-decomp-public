#include "types.h"

typedef struct N { u8 pad0[0xc]; s32 f0c; s32 f10; u8 pad1[4]; struct N *n18; } N;
typedef struct L { struct L *prev; struct L *next; u8 pad[0xec - 8]; s32 fec; s32 ff0; u8 pad2[4]; N *ff8; } L;
typedef struct G { s32 f0; L *head; L *tail; } G;
extern G *data_02128b80;

void func_0202ffb0(s32 a, s32 b)
{
    L *l = data_02128b80->head;
    L *nx;
    N *n;
    goto c;
bb:
    nx = l->next;
    if (l->fec == a) l->fec = b;
    if (l->ff0 == a) l->ff0 = b;
    n = l->ff8;
    goto c2;
b2:
    if (n->f0c == a) {
        n->f0c = b;
    } else if (n->f10 == a) {
        n->f10 = b;
    }
    n = n->n18;
c2:
    if (n != 0) goto b2;
    l = nx;
c:
    if (l != 0) goto bb;
}
