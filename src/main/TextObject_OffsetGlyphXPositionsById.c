#include "types.h"
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off

typedef struct E { u8 v; u8 p; u16 low : 10; u16 mid : 5; u16 flag : 1; } E;
typedef struct N { u8 pad0[4]; struct N *next; s16 id; u8 pad1[0x1a]; E e[1]; } N;
extern N *gTextObjectLists;

void TextObject_OffsetGlyphXPositionsById(s32 id, s32 i, s32 offsetPixels)
{
    N *n = gTextObjectLists;
    goto pc;
pb:
    if (id == n->id) {
        goto lc;
    body:
        if (n->e[i].flag == 1) {
            n->e[i].v += offsetPixels;
        }
        i++;
    lc:
        if (i < 0x3e) goto body;
        return;
    }
    n = n->next;
pc:
    if (n != 0) goto pb;
}
