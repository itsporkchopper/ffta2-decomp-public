#include "types.h"

typedef struct N { u8 pad0[4]; struct N *next; s16 id; s16 x; s16 y; } N;
extern N *data_021299d0;

s32 func_0204cd80(s32 id)
{
    N *n = data_021299d0;
    goto cond;
body:
    if (id == n->id) return n->y;
    n = n->next;
cond:
    if (n != 0) goto body;
    return 0;
}
