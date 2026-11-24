#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off

extern s32 gItemInfoDetailTextHandles[];

extern void Obj_DestroyById(void *p);
extern void ItemInfo_ClearItemIcon(u32 idx, u32 a);

void ItemInfo_ClearDetailContent(void)
{
    s32 i;
    i = 0;
    goto c;
b:
    if (gItemInfoDetailTextHandles[i] != -1) Obj_DestroyById(&gItemInfoDetailTextHandles[i]);
    gItemInfoDetailTextHandles[i] = -1;
    ((u16 *)(gItemInfoDetailTextHandles + 10))[i] = -1;
    i++;
c:
    if (i < 10) goto b;
    i = 0;
    goto c2;
b2:
    if (i == 6) ItemInfo_ClearItemIcon((u8)i, 1);
    else ItemInfo_ClearItemIcon((u8)i, 3);
    i++;
c2:
    if (i < 7) goto b2;
}
