#include "types.h"

typedef struct N { u8 pad0[4]; struct N *next; s16 id; u8 pad1[0x16]; u8 f20_0 : 1; } N;
extern N *gTextObjectLists;

void TextObject_SetVisibleById(s32 id, u8 v)
{
    N *n;
    if (id == -1) return;
    n = gTextObjectLists;
    goto cond;
body:
    if (id == n->id) {
        n->f20_0 = v;
        return;
    }
    n = n->next;
cond:
    if (n != 0) goto body;
}
