#include "types.h"
typedef struct N { struct N *next; u8 pad[0xc]; u32 f10, f14; } N;
typedef struct { u8 pad[0xa8]; N *list; } S;
u32 Battle_FindPositionOverrideOriginalUnit(S *s, u32 k)
{
    N *n = s->list;
    goto cond;
body:
    if (n->f14 == k) return n->f10;
    n = n->next;
cond:
    if (n != 0) goto body;
    return 0;
}
