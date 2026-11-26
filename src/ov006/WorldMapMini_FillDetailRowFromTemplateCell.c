#include "types.h"

void WorldMapMini_FillDetailRowFromTemplateCell(u16 *map, s32 row)
{
    s32 j, i, z;
    u16 *src;
    src = map + 0xa1;
    map = map + (row * 0x80 + 0xc1);
    i = 0;
    z = i;
    goto c1;
b1:
    j = z;
    goto c2;
b2:
    map[j] = *src;
    j++;
c2:
    if (j < 0x1f) goto b2;
    map += 0x20;
    i++;
c1:
    if (i < 4) goto b1;
}
