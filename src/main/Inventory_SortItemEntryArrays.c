#include "types.h"
#include "save_data.h"
extern SaveInventoryEntry *Inventory_GetEntryArrayForItem(u32 itemId, s32 *n);
extern void Array_SortRecordsWithWorkspace(void *tmp, void *base, u32 size, s32 n, void *cmp);
extern s32 Inventory_CompareItemEntriesBySortKeyAndId();
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
#define BLK(A) \
    groupEntries = Inventory_GetEntryArrayForItem(A, &n); \
    i = 0; \
    goto XCAT(cond, __LINE__); \
    XCAT(body, __LINE__): \
    if (groupEntries[i].itemId == 0) { n = i; goto XCAT(out, __LINE__); } \
    i++; \
    XCAT(cond, __LINE__): \
    if (i < n) goto XCAT(body, __LINE__); \
    XCAT(out, __LINE__): \
    if (n > 1) Array_SortRecordsWithWorkspace(sortWorkspace, groupEntries, 4, n, Inventory_CompareItemEntriesBySortKeyAndId);
#define XCAT2(a, b) a##b
#define XCAT(a, b) XCAT2(a, b)
void Inventory_SortItemEntryArrays(void)
{
    s32 n;
    u8 sortWorkspace[0x64];
    SaveInventoryEntry *groupEntries;
    s32 i;
    BLK(0)
    BLK(0x19c)
    BLK(0x1af)
}
