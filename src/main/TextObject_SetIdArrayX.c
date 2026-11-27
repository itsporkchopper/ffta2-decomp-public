#include "types.h"

typedef struct N { u8 pad0[4]; struct N *next; s16 id; s16 x; } N;
extern N *gTextObjectLists;

void TextObject_SetIdArrayX(s16 *ids, s32 n, s16 x)
{
    s32 i = 0;
    N *p;
    s32 id;
    goto cond;
body:
    id = ids[i];
    if (id != -1) {
        p = gTextObjectLists;
        goto pc;
    pb:
        if (p->id == id) {
            p->x = x;
            goto next;
        }
        p = p->next;
    pc:
        if (p != 0) goto pb;
    }
next:
    i++;
cond:
    if (i < n) goto body;
}
