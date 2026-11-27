#include "types.h"
typedef struct N { struct N *next; u8 p0[0xc]; u32 f10; u32 f14; u8 p1[8]; u32 f20; u16 f24; } N;
extern N **Battle_GetCurrentAiActionList(void);
s32 Battle_ReadAiActionCandidate(void *a, s32 idx, u32 *o32, u16 *o16)
{
    N *n = *Battle_GetCurrentAiActionList();
    s32 i = 0;
    goto c;
b:
    if (i == idx) {
        *o32 = n->f10;
        *o16 = n->f24;
        if (n->f20 & 0x108) return -1;
        return n->f14;
    }
    n = n->next;
    i++;
c:
    if (n != 0) goto b;
    return -1;
}
