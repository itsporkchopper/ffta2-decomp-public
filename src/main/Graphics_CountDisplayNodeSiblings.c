#include "types.h"
typedef struct N { u8 pad[0x2c]; struct N *next; } N;
s32 Graphics_CountDisplayNodeSiblings(N *n)
{
    s32 c = 0;
    goto cond;
body:
    n = n->next;
    c++;
cond:
    if (n != 0) goto body;
    return c;
}
