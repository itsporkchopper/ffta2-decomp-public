#include "types.h"
#pragma opt_propagation off
#pragma opt_strength_reduction off

typedef struct E { u8 v; u8 p; u16 low : 10; u16 mid : 5; u16 flag : 1; } E;
typedef struct N { u8 pad0[4]; struct N *next; s16 id; u8 pad1[0x12]; u32 f1c; u8 pad2[4]; E e[1]; } N;
extern N *gTextObjectLists;

void TextObject_SetAllGlyphPaletteOffsetsById(s32 id, s32 v)
{
    s32 i;
    N *n;
    if (id == -1) return;
    n = gTextObjectLists;
    goto pc;
pb:
    if (id == n->id) {
        i = 0;
        goto lc;
    body:
        n->e[i].mid = (u16)v;
        i++;
    lc:
        if (n->e[i].flag == 1) goto body;
        return;
    }
    n = n->next;
pc:
    if (n != 0) goto pb;
}
