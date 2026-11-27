#include "types.h"

typedef struct { u8 pad[0xc]; u32 fc; } I;
typedef struct N { struct N *next; u8 pad[0xc]; I *p10; } N;

N *UnitActor_FindAnimationListNodeByKey(N *n, u32 v)
{
    goto cond;
body:
    if (n->p10 != 0 && n->p10->fc == v) return n;
    n = n->next;
cond:
    if (n != 0) goto body;
    return 0;
}
