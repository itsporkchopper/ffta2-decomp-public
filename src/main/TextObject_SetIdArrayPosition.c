#include "types.h"

typedef struct N {
    u8 pad0[4]; struct N *next; s16 id; s16 x; s16 y;
    u8 pad1[0x119]; u8 w; u8 pad2[0x20]; s32 mode : 3;
} N;
extern N *gTextObjectLists;

void TextObject_SetIdArrayPosition(s16 *ids, s32 n, s32 x, s32 y)
{
    s32 i = 0;
    N *p;
    goto cond;
body:
    p = gTextObjectLists;
    goto pc;
pb:
    if (p->id == ids[i]) {
        p->x = x;
        p->y = y;
        switch (p->mode) {
        case 0: break;
        case 1: p->x = p->x - (p->w / 2); break;
        case 2: p->x = p->x - p->w; break;
        default: break;
        }
        goto next;
    }
    p = p->next;
pc:
    if (p != 0) goto pb;
next:
    i++;
cond:
    if (i < n) goto body;
}
