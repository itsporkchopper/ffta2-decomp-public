#include "types.h"

typedef struct E { u8 v; u8 p; u16 low : 10; u16 mid : 5; u16 flag : 1; } E;
typedef struct N { u8 pad0[4]; struct N *next; s16 id; u8 pad1[0x12]; u32 f1c; u8 pad2[4]; E e[1]; } N;
extern N *gTextObjectLists;

s32 TextObject_IsGlyphRevealCompleteById(s32 id, s32 i)
{
    N *n = gTextObjectLists;
    goto cond;
body:
    if (id == n->id) {
        if (n->f1c != 0) return 0;
        return n->e[i].low == 0;
    }
    n = n->next;
cond:
    if (n != 0) goto body;
    return 0;
}
