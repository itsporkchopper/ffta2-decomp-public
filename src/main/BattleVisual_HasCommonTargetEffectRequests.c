#include "types.h"

typedef struct { u8 pad[0x1a]; u8 stepCount : 4; } UnitVisualLinkPrefixView;

#pragma opt_strength_reduction off
s32 BattleVisual_HasCommonTargetEffectRequests(UnitVisualLinkPrefixView *unitLink) {
    s32 i = 0;
    goto cond;
body:
    if (((u32)*(u16 *)((u8 *)unitLink + 0x68 + i * 0x38) << 21) >> 31) return 1;
    i++;
cond:
    if (i < ((volatile UnitVisualLinkPrefixView *)unitLink)->stepCount) goto body;
    return 0;
}
#pragma opt_strength_reduction reset
