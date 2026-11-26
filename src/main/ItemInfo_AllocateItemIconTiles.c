#include "types.h"

extern u32 gItemInfoIconCharOffsets[];
extern u32 SubBgChar_AllocBytes(u32 a, u32 b);

void ItemInfo_AllocateItemIconTiles(void)
{
    s32 iconSlot;
    iconSlot = 0;
    goto c;
b:
    gItemInfoIconCharOffsets[iconSlot] = SubBgChar_AllocBytes(iconSlot == 6 ? 1 : 3, 0x80);
    iconSlot++;
c:
    if (iconSlot < 7) goto b;
}
