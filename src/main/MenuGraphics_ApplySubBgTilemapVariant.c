#include "types.h"

extern u8 data_0213195c[];
extern u8 data_02131988[];
extern u8 data_02131904[];
extern u8 data_02131930[];
extern void MI_CpuCopy8(void *src, void *dst, u32 n);

void MenuGraphics_ApplySubBgTilemapVariant(u8 *o, s32 flag)
{
    u8 *a;
    u8 *b;
    if (flag != 0) {
        a = data_0213195c;
        b = data_02131988;
    } else {
        a = data_02131904;
        b = data_02131930;
    }
    MI_CpuCopy8(a, o + 0x188 + 0x400, 0x2c);
    MI_CpuCopy8(b, o + 0x1c8 + 0x400, 0x2c);
}
