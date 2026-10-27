#include "types.h"

void func_ov006_021345b8(u16 *map, s32 row)
{
    s32 j;
    u8 i;
    vu16 *dst;
    s32 z;
    vu16 *src;
    dst = (vu16 *)((u32)map + ((((u32)row << 7) + 0xc1) << 1));
    src = map + 0xc1;
    i = 0;
    z = i;
    goto c1;
b1:
    j = z;
    goto c2;
b2:
    {
        u16 old = dst[j];
        u16 cell = src[j];
        dst[j] = old & 0x8000;
        dst[j] = dst[j] | (u16)(cell & 0xfff);
    }
    j++;
c2:
    if (j < 0x1f) goto b2;
    dst += 0x20;
    src += 0x20;
    i++;
c1:
    if (i < 4) goto b1;
}
