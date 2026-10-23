#include "types.h"

typedef struct N { u8 pad0[4]; struct N *next; s16 id; } N;
extern N *data_021299d0;

N *func_0204c7ac(s32 id)
{
    N *n;
    if (id == -1) return 0;
    n = data_021299d0;
    goto cond;
body:
    if (id == n->id) return n;
    n = n->next;
cond:
    if (n != 0) goto body;
    return 0;
}
