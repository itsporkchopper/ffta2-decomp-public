#include "types.h"

typedef struct N { u8 pad0[4]; struct N *next; s16 id; u8 pad1[0x112]; u32 f11c; } N;
extern N *gTextObjectLists;
extern s32 Text_GetLineWidth(u32 encodedText, s32 unused);

s32 TextObject_GetLineWidth(s32 id)
{
    N *n = gTextObjectLists;
    goto cond;
body:
    if (id == n->id) return Text_GetLineWidth(n->f11c, 0);
    n = n->next;
cond:
    if (n != 0) goto body;
    return 0;
}
