#include "types.h"

typedef struct { u8 pad[0x1a]; u8 cnt : 4; } S;

#pragma opt_strength_reduction off
s32 BattleVisual_HasCommonTargetEffectRequests(S *s) {
    s32 i = 0;
    goto cond;
body:
    if (((u32)*(u16 *)((u8 *)s + 0x68 + i * 0x38) << 21) >> 31) return 1;
    i++;
cond:
    if (i < ((volatile S *)s)->cnt) goto body;
    return 0;
}
#pragma opt_strength_reduction reset
