#include "types.h"

extern u8 gMenuGraphicsSubScreenVariant1TilemapRow0[];
extern u8 gMenuGraphicsSubScreenVariant1TilemapRow1[];
extern u8 gMenuGraphicsSubScreenVariant0TilemapRow0[];
extern u8 gMenuGraphicsSubScreenVariant0TilemapRow1[];
extern void MI_CpuCopy8(void *src, void *dst, u32 n);

void MenuGraphics_ApplySubBgTilemapVariant(u8 *o, s32 flag)
{
    u8 *a;
    u8 *b;
    if (flag != 0) {
        a = gMenuGraphicsSubScreenVariant1TilemapRow0;
        b = gMenuGraphicsSubScreenVariant1TilemapRow1;
    } else {
        a = gMenuGraphicsSubScreenVariant0TilemapRow0;
        b = gMenuGraphicsSubScreenVariant0TilemapRow1;
    }
    MI_CpuCopy8(a, o + 0x188 + 0x400, 0x2c);
    MI_CpuCopy8(b, o + 0x1c8 + 0x400, 0x2c);
}
