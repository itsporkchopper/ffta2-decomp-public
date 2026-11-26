#include "types.h"

extern u8 gItemInfoItemNameObjectId[];
extern u8 data_0211e890[];
extern void Obj_DestroyById(void *p);
extern void ItemInfo_ClearItemIcon(s32 a, s32 b);

void ItemInfo_ClearItemName(void)
{
    Obj_DestroyById(gItemInfoItemNameObjectId);
    Obj_DestroyById(data_0211e890);
    ItemInfo_ClearItemIcon(6, 1);
}
