#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#include "types.h"

typedef struct {
    u8 pad0[4];
    u32 parentAddress;
    u8 pad1[0x60];
    s16 drawPriority;
} UiObjectPriorityAccess;

typedef struct {
    UiObjectPriorityAccess *object;
    s16 drawPriority;
    s16 insertionIndex;
} UiPrioritySortEntry;

typedef struct {
    UiObjectPriorityAccess *registeredObjects[28];
    UiObjectPriorityAccess *orderedObjects[28];
    u32 n;
} UiObjectRegistryAccess;

extern UiObjectRegistryAccess gUiObjectRegistry;
extern void MI_CpuFill8(void *destination, s32 fillValue, u32 byteCount);
extern s32 UiObj_ComparePriorityEntries();
extern void Array_SortRecordsWithWorkspace(void *workspace, void *records, u32 recordSize, u32 recordCount, void *compare);

void UiObj_RebuildOrderedRegistry(void)
{
    UiObjectRegistryAccess *registry;
    s32 i;
    u8 sortWorkspace[0x68];
    s32 parentlessCount;
    UiPrioritySortEntry sortEntries[28];
    UiObjectPriorityAccess *object;
    s32 entryCount;
    registry = &gUiObjectRegistry;

    MI_CpuFill8(sortEntries, 0, 0xe0);
    entryCount = 0;
    i = 0;
    goto c1;
b1:
    object = registry->registeredObjects[i];
    if (object != 0 && object->parentAddress == 0) {
        sortEntries[entryCount].object = object;
        *(s16 *)((u8 *)sortEntries + 6 + entryCount * 8) = entryCount;
        *(s16 *)((u8 *)sortEntries + 4 + entryCount * 8) = object->drawPriority;
        entryCount++;
    }
    i++;
c1:
    if (i < 0x1c) goto b1;
    parentlessCount = entryCount;
    i = 0;
    goto c2;
b2:
    object = registry->registeredObjects[i];
    if (object != 0 && object->parentAddress != 0) {
        sortEntries[entryCount].object = object;
        *(s16 *)((u8 *)sortEntries + 6 + entryCount * 8) = entryCount;
        *(s16 *)((u8 *)sortEntries + 4 + entryCount * 8) = object->drawPriority;
        entryCount++;
    }
    i++;
c2:
    if (i < 0x1c) goto b2;
    if (parentlessCount > 0) {
        Array_SortRecordsWithWorkspace(sortWorkspace, sortEntries, 8, parentlessCount, UiObj_ComparePriorityEntries);
    }
    MI_CpuFill8(registry->orderedObjects, 0, 0x70);
    entryCount = 0;
    i = 0;
    goto c3;
b3:
    {
        UiObjectPriorityAccess *entryObject = sortEntries[i].object;
        i++;
        if (entryObject != 0) {
            registry->orderedObjects[entryCount] = entryObject;
            entryCount++;
        }
    }
c3:
    if (i < 0x1c) goto b3;
}
