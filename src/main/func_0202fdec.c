#include "types.h"

typedef struct L { struct L *prev; struct L *next; } L;
typedef struct G { s32 f0; L *head; L *tail; } G;
extern G *data_02128b80;
extern L *data_02128b7c;
extern s32 func_0202e9a8(L *l, s32 t);
extern void func_0202f9ac(L *l);

void func_0202fdec(s32 t)
{
    L *l;
    L *nx;
    data_02128b80->f0 += t >> 12;
    l = data_02128b80->head;
    goto c;
b:
    nx = l->next;
    data_02128b7c = l;
    if (func_0202e9a8(l, t) == 0) func_0202f9ac(l);
    l = nx;
c:
    if (l != 0) goto b;
}
