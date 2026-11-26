#include "types.h"

void WorldMapMini_CopyDetailRowTemplateTiles(vu16 *map, s32 row)
{
    s32 j;
    s32 i;
    u16 *src;
    src = (u16 *)map + 0xc1;
    map = map + ((row << 7) + 0xc1);
    i = 0;
    goto c1;
b1:
    j = 0;
    goto c2;
b2:
    {
        u16 old = map[j];
        u16 cell = src[j];
        map[j] = old & 0x8000;
        map[j] = map[j] | (u16)(cell & 0xfff);
    }
    j++;
c2:
    if (j < 0x1f) goto b2;
    map += 0x20;
    src += 0x20;
    i++;
c1:
    if (i < 4) goto b1;
}
