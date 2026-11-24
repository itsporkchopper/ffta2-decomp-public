#include "types.h"

extern u8 *data_02132674[];
extern void DC_FlushRange(void *p, u32 n);
extern void GXS_LoadBG2Scr(void *p, s32 a, s32 b);

#pragma opt_strength_reduction off
void ItemInfo_UploadStatTilemap(u32 tilemapIndex)
{
    s32 row;
    DC_FlushRange(data_02132674[tilemapIndex], 0x68);
    row = 0;
    goto cond;
body:
    GXS_LoadBG2Scr(data_02132674[tilemapIndex] + row * 8, (((row + 9) << 5) + 12) << 1, 8);
    row++;
cond:
    if (row < 0xd) goto body;
}
#pragma opt_strength_reduction reset
