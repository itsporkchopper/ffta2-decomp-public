#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off

extern void MI_CpuCopy8(u8 *, u8 *, u32);

void Graphics_Flip4bppTileHorizontally(u8 *tileData)
{
    u8 flippedTile[0x20];
    s32 i = 0;
    s32 j;
    goto ocond;
obody:
    j = 0;
    goto icond;
ibody:
    {
        s32 sourceByte = tileData[(3 - j) + i * 4];
        flippedTile[j + i * 4] = (((u32)sourceByte << 28) >> 24) | ((sourceByte & 0xf0) >> 4);
        j++;
    }
icond:
    if (j < 4) goto ibody;
    i++;
ocond:
    if (i < 8) goto obody;
    MI_CpuCopy8(flippedTile, tileData, 0x20);
}
