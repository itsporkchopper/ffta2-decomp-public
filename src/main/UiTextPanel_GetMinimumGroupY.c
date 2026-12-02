#include "types.h"
typedef struct { u8 pad[0x1e]; s16 h1e; u8 pad2[0x88 - 0x20]; s32 pad3 : 19; s32 f : 1; } P;
extern P *UiTextPanel_FindInUseBySelectors(u32, u32);
u32 UiTextPanel_GetMinimumGroupY(u32 horizontalGroupIndex)
{
    u8 i;
    s32 m;
    m = 0xc0;
    i = 0;
    goto cond;
body:
    {
        P *p = UiTextPanel_FindInUseBySelectors(horizontalGroupIndex, i);
        if (p != 0 && p->f == 0) {
            if (p->h1e < m) m = p->h1e;
        }
    }
    i++;
cond:
    if (i < 3) goto body;
    return m & 0xff;
}
