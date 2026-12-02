#include "types.h"

typedef struct N { u8 pad0[4]; struct N *next; s16 id; u8 pad1[0x11a]; s16 f124; } N;
extern N *gTextObjectLists;

void TextObject_SetColorById(s32 textObjectId, s16 v)
{
    N *n;
    if (textObjectId == -1) return;
    n = gTextObjectLists;
    goto cond;
body:
    if (textObjectId == n->id) {
        n->f124 = v;
        return;
    }
    n = n->next;
cond:
    if (n != 0) goto body;
}
