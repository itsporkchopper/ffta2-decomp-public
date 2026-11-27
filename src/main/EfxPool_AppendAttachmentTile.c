#include "types.h"
#pragma opt_strength_reduction off

extern u8 gEfxFirstAttachmentTileKey[];

u32 EfxPool_AppendAttachmentTile(u32 a, u8 b, u8 c)
{
    s32 i;

    if (a == 0 || a > 8) {
        return 0;
    }
    i = 0;
    goto cond;
body:
    if (gEfxFirstAttachmentTileKey[i * 3] == 0) {
        gEfxFirstAttachmentTileKey[i * 3] = a;
        (gEfxFirstAttachmentTileKey + 1)[i * 3] = b;
        (gEfxFirstAttachmentTileKey + 2)[i * 3] = c;
        return 1;
    }
    i++;
cond:
    if (i < 8) goto body;
    return 0;
}
