#include "types.h"

typedef struct { s32 f0, f4, referenceCount, resourceEntryIndex, textureHeapAddress; } DisplayResourceEntryView;
typedef struct { u8 pad[0x6b8]; s32 f6b8; } S;
typedef struct { u8 pad[0x6d4]; s32 f6d4; } S2;

extern s32 *List_FindByKey(s32 node, u32 key);
extern DisplayResourceEntryView *BattleVisual_FindUnusedDisplayResourceSlot(void *displayContext);
extern void *Graphics_GetDisplayResourceEntry(u8 *entryResourceAddress, u32 resourceEntryIndex);
extern s32 Graphics_CalculateDisplayTextureBytes(u8 *displayResourceEntry);
extern u32 Heap_AllocById(s32 heapIndex, u32 sizeBytes);
extern void Graphics_QueueDisplayResourceEntryTransfer(s32 a, s32 i, s32 c);
extern s32 List_Prepend(s32 a, DisplayResourceEntryView *node);

s32 BattleVisual_AcquireDisplayResource(u8 *displayContext, s32 resourceEntryIndex)
{
    s32 *existingEntry;
    DisplayResourceEntryView *freeEntry;
    u8 *resourceEntry;

    existingEntry = List_FindByKey(*(s32 *)(displayContext + 0x6b8), resourceEntryIndex);
    if (existingEntry != 0) {
        existingEntry[2]++;
        return 1;
    }
    freeEntry = BattleVisual_FindUnusedDisplayResourceSlot(displayContext);
    if (freeEntry == 0) return 0;
    freeEntry->referenceCount++;
    freeEntry->resourceEntryIndex = resourceEntryIndex;
    resourceEntry = Graphics_GetDisplayResourceEntry(*(u8 **)(displayContext + 0x6d4), resourceEntryIndex);
    freeEntry->textureHeapAddress = Heap_AllocById(8, Graphics_CalculateDisplayTextureBytes(resourceEntry));
    Graphics_QueueDisplayResourceEntryTransfer(*(s32 *)(displayContext + 0x6d4), resourceEntryIndex, freeEntry->textureHeapAddress);
    *(s32 *)(displayContext + 0x6b8) = List_Prepend(*(s32 *)(displayContext + 0x6b8), freeEntry);
    return 1;
}
