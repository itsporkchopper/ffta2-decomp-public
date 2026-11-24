#include "types.h"

typedef struct L { struct L *prev; struct L *next; } L;
typedef struct G { s32 f0; L *head; L *tail; } G;
extern G *data_02128b80;
extern L *gEfxCurrentNode;
extern void func_0202ecf8(L *l);

void func_0202feec(void)
{
    L *l = data_02128b80->head;
    L *nx;
    goto c;
b:
    nx = l->next;
    gEfxCurrentNode = l;
    func_0202ecf8(l);
    l = nx;
c:
    if (l != 0) goto b;
}
