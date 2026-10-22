#include "types.h"

typedef struct L { struct L *prev; struct L *next; u8 pad[8]; s32 id; } L;
typedef struct G { L *f0; L *head; L *tail; } G;
extern G *data_02128b80;
extern void func_0202f9ac(L *l);

void func_0202fd64(s32 k)
{
    L *l = data_02128b80->head;
    L *nx;
    goto c;
b:
    nx = l->next;
    if ((u8)l->id == k) func_0202f9ac(l);
    l = nx;
c:
    if (l != 0) goto b;
}
