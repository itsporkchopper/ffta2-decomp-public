#include "types.h"

void func_ov006_021345b8(u16 *map, s32 row)
{
    s32 j, i, z;
    u16 *src;
    u16 *dst;
    dst = map + (row * 0x80 + 0xc1);
    src = map + 0xc1;
    i = 0;
    z = i;
    goto c1;
b1:
    j = z;
    goto c2;
b2:
    dst[j] &= 0x8000;
    dst[j] |= src[j] & 0xfff;
    j++;
c2:
    if (j < 0x1f) goto b2;
    dst += 0x20;
    src += 0x20;
    i++;
c1:
    if (i < 4) goto b1;
}
