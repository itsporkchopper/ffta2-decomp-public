#include "types.h"

extern u32 gItemInfoIconCharOffsets[];
extern void func_020a2190(u32 a, u32 b);

void ItemInfo_ReleaseItemIconTiles(void)
{
    s32 iconSlot;
    iconSlot = 0;
    goto c;
b:
    func_020a2190(iconSlot == 6 ? 1 : 3, gItemInfoIconCharOffsets[iconSlot]);
    gItemInfoIconCharOffsets[iconSlot] = -1;
    iconSlot++;
c:
    if (iconSlot < 7) goto b;
}
