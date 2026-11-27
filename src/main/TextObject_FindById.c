#include "types.h"

typedef struct N { u8 pad0[4]; struct N *next; s16 id; } N;
extern N *gTextObjectLists;

N *TextObject_FindById(s32 id)
{
    N *n;
    if (id == -1) return 0;
    n = gTextObjectLists;
    goto cond;
body:
    if (id == n->id) return n;
    n = n->next;
cond:
    if (n != 0) goto body;
    return 0;
}
