#include "types.h"

typedef struct L { struct L *prev; struct L *next; u8 pad[6]; u8 b0e; u8 b0f; s32 id; } L;
typedef struct G { s32 f0; L *head; L *tail; } G;
extern G *data_02128b80;

L *func_0202ff28(s32 a, s32 b, s32 c)
{
    L *l = data_02128b80->head;
    L *nx;
    goto cc;
bb:
    nx = l->next;
    if (l->id == a && l->b0e == b && l->b0f == c) return l;
    l = nx;
cc:
    if (l != 0) goto bb;
    return 0;
}
