#include "types.h"

typedef struct N { u8 pad0[4]; struct N *next; s16 id; s16 x; s16 y; } N;
extern N *gTextObjectLists;

void TextObject_TranslateIdArray(s16 *ids, s32 n, s32 dx, s32 dy)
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
            p->x += dx;
            p->y += dy;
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
