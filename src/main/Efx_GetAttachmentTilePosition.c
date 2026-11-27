#include "types.h"
#pragma opt_strength_reduction off

extern u8 gEfxFirstAttachmentTileKey[];
extern u8 gEfxFirstAttachmentTileX[];
extern u8 data_02128052[];

void Efx_GetAttachmentTilePosition(u32 a, u8 *b, u8 *c)
{
    s32 i;

    if (a == 0) {
        return;
    }
    if (a > 8) {
        return;
    }
    i = 0;
    goto cond;
body:
    if (a == gEfxFirstAttachmentTileKey[i * 3]) {
        *b = gEfxFirstAttachmentTileX[i * 3];
        *c = data_02128052[i * 3];
        return;
    }
    i++;
cond:
    if (i < 8) goto body;
    *b = 0;
    *c = 0;
}
