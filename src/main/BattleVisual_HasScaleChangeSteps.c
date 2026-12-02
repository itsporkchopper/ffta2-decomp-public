#include "types.h"

typedef struct { u8 pad[0x1a]; u8 cnt : 4; } S;

extern s32 BitArray_Test(void *p, s32 i);

#pragma opt_strength_reduction off
s32 BattleVisual_HasScaleChangeSteps(S *unitLink) {
    s32 i = 0;
    goto cond;
body:
    if (BitArray_Test((u8 *)unitLink + 0x88 + i * 0x38, 0xb) != 0 || BitArray_Test((u8 *)unitLink + 0x7c + i * 0x38, 0xb) != 0) return 1;
    i++;
cond:
    if (i < unitLink->cnt) goto body;
    return 0;
}
#pragma opt_strength_reduction reset
