#include "types.h"

typedef struct L { struct L *prev; struct L *next; } L;
typedef struct G { L *f0; L *head; L *tail; } G;
extern G *data_02128b80;
extern void EfxNode_Release(L *l);

void EfxNode_ReleaseAll(void)
{
    L *l = data_02128b80->head;
    L *nx;
    goto c;
b:
    nx = l->next;
    EfxNode_Release(l);
    l = nx;
c:
    if (l != 0) goto b;
    data_02128b80->head = 0;
    data_02128b80->tail = 0;
    data_02128b80->f0 = 0;
}
