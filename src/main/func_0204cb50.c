#include "types.h"

typedef struct N { u8 pad0[4]; struct N *next; s16 id; s16 x; } N;
extern N *data_021299d0;

s32 func_0204cb50(s32 id)
{
    N *n = data_021299d0;
    goto cond;
body:
    if (id == n->id) return n->x;
    n = n->next;
cond:
    if (n != 0) goto body;
    return 0;
}
