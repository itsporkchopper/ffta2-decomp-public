#include "types.h"

typedef struct L { struct L *prev; struct L *next; u8 pad[8]; s32 id; } L;
typedef struct G { L *f0; L *head; L *tail; } G;
extern G *data_02128b80;
extern void EfxNode_Release(L *l);

void EfxNode_ReleaseExceptSerial(s32 k)
{
    L *l = data_02128b80->head;
    L *nx;
    goto c;
b:
    nx = l->next;
    if ((u8)l->id != k) EfxNode_Release(l);
    l = nx;
c:
    if (l != 0) goto b;
}
