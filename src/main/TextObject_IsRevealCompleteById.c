#include "types.h"
#pragma opt_propagation off
#pragma opt_strength_reduction off

typedef struct E { u8 v; u8 p; u16 low : 10; u16 mid : 5; u16 flag : 1; } E;
typedef struct N { u8 pad0[4]; struct N *next; s16 id; u8 pad1[0x12]; u32 f1c; u8 pad2[4]; E e[1]; } N;
extern N *gTextObjectLists;

s32 TextObject_IsRevealCompleteById(s32 textObjectId)
{
    N *textObject = gTextObjectLists;
    s32 i;
    goto pc;
pb:
    if (textObjectId == textObject->id) {
        if (textObject->f1c != 0) return 0;
        i = 0;
        goto lc;
    body:
        if (textObject->e[i].low != 0) return 0;
        i++;
    lc:
        if (textObject->e[i].flag == 1) goto body;
        return 1;
    }
    textObject = textObject->next;
pc:
    if (textObject != 0) goto pb;
    return 0;
}
