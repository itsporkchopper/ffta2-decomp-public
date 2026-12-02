#include "types.h"

typedef struct N { u8 pad0[4]; struct N *next; s16 id; u8 pad1[0x13e]; u32 f148; } N;
extern N *gTextObjectLists;

void TextObject_SetRevealSoundEnabled(s32 id, s32 enabled)
{
    N *n = gTextObjectLists;
    goto cond;
body:
    if (id == n->id) {
        if (enabled != 0) n->f148 |= 8;
        else n->f148 &= ~8;
        return;
    }
    n = n->next;
cond:
    if (n != 0) goto body;
}
