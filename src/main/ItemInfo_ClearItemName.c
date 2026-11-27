#include "types.h"

extern u8 gItemInfoItemNameObjectId[];
extern u8 gItemInfoItemNameCleanupObjectId[];
extern void Obj_DestroyById(void *p);
extern void ItemInfo_ClearItemIcon(s32 a, s32 b);

void ItemInfo_ClearItemName(void)
{
    Obj_DestroyById(gItemInfoItemNameObjectId);
    Obj_DestroyById(gItemInfoItemNameCleanupObjectId);
    ItemInfo_ClearItemIcon(6, 1);
}
