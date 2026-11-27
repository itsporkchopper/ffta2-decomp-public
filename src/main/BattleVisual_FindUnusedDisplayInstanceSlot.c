#include "types.h"
typedef struct { u8 pad[0x10]; s32 f10; u8 pad2[0x18]; s32 f2c; u8 pad3[4]; } E34;
#pragma opt_strength_reduction off
E34 *BattleVisual_FindUnusedDisplayInstanceSlot(E34 *p)
{
    u32 i = 0;
    goto cond;
body:
    if (p[i].f10 == 0) {
        p[i].f2c = -1;
        return &p[i];
    }
    i++;
cond:
    if (i < 12) goto body;
    return 0;
}
