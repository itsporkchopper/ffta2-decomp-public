#include "types.h"
#pragma opt_common_subs off
#pragma opt_loop_invariants off

extern struct { u8 pad[0x2b6]; u8 f2b6; u8 p[5]; s32 f2bc; } gGraphicsCurrentScreenFadeValues;
extern struct { s32 k; u8 pad[28]; } gGraphicsFirstActorPaletteTransformAddress[];

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void Graphics_RecordUntrackedPaletteAllocation(s32 key)
{
    s32 i = 0;
    goto cond;
body:
    if (key == gGraphicsFirstActorPaletteTransformAddress[i].k) {
        return;
    }
    i++;
cond:
    if (i < gGraphicsCurrentScreenFadeValues.f2b6) goto body;
    gGraphicsCurrentScreenFadeValues.f2bc = key;
}
