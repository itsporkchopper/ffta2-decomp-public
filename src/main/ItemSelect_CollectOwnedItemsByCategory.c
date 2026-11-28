#include "types.h"

typedef struct { u8 pad[4]; u8 categoryId; } ItemSelectExtendedItemCategoryAccess;
extern s32 Inventory_GetOwnedCount(u32 itemId);
extern ItemSelectExtendedItemCategoryAccess *SystemData_GetExtendedItemRecord(u32 itemId);

u32 ItemSelect_CollectOwnedItemsByCategory(u32 categoryId, u16 *itemIdsOut, s32 maximumCount)
{
    s32 itemOffset;
    u32 collectedCount;
    ItemSelectExtendedItemCategoryAccess *itemRecord;
    itemOffset = collectedCount = 0;
    goto cond;
body:
    if (Inventory_GetOwnedCount((u16)(itemOffset + 0x1af)) == 0) goto next;
    if (categoryId != 0xff) {
        itemRecord = SystemData_GetExtendedItemRecord(itemOffset + 0x1af);
        if (itemRecord == 0) goto next;
        if (itemRecord->categoryId != categoryId) goto next;
    }
    if (itemIdsOut != 0 && maximumCount != 0) itemIdsOut[collectedCount] = itemOffset + 0x1af;
    collectedCount = (collectedCount + 1) & 0xff;
    if (maximumCount == 0) goto next;
    if ((s32)collectedCount >= maximumCount) goto done;
next:
    itemOffset++;
cond:
    if (itemOffset < 0xcc) goto body;
done:
    return collectedCount;
}
