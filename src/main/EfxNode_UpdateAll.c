#include "types.h"

typedef struct L { struct L *prev; struct L *next; } L;
typedef struct G { s32 f0; L *head; L *tail; } G;
extern G *data_02128b80;
extern L *gEfxCurrentNode;
extern s32 func_0202e9a8(L *l, s32 t);
extern void EfxNode_Release(L *l);

void EfxNode_UpdateAll(s32 t)
{
    L *l;
    L *nx;
    data_02128b80->f0 += t >> 12;
    l = data_02128b80->head;
    goto c;
b:
    nx = l->next;
    gEfxCurrentNode = l;
    if (func_0202e9a8(l, t) == 0) EfxNode_Release(l);
    l = nx;
c:
    if (l != 0) goto b;
}
