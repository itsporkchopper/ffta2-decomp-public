#include "types.h"

#pragma opt_strength_reduction off
extern u8 *gWorldMap;

u8 *WorldMap_AllocateEffectSlot(void)
{
    u8 *b;
    s32 i, off;
    b = gWorldMap + 0x2e0;
    i = 0;
    goto cond;
body:
    off = i * 0x58;
    if (*(s16 *)(b + off) == 0) {
        *(s16 *)(b + off) = 1;
        *(s32 *)(gWorldMap + off + 0x32c) = 0x1f;
        *(s32 *)(gWorldMap + off + 0x2ec) = 0;
        *(s32 *)(gWorldMap + off + 0x330) = 1;
        *(s32 *)(gWorldMap + off + 0x334) = 1;
        return gWorldMap + 0x2e0 + off;
    }
    i++;
cond:
    if (i < 0x20) goto body;
    return 0;
}
