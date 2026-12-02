#include "menu_graphics_unit_resource_io.h"
#include "menu_graphics_unit_resource.h"

extern u32 gMenuGraphicsSubDisplayTransitionOffsetX[];
extern u32 gMenuGraphicsLowerSubDisplayTextObjectId[];
extern void MenuGraphics_InitializeState(void);
extern s32 UnitList_CollectUnits(u32, u32, u32 *, u32);
extern MenuGraphicsUnitTransferSlot *MenuGraphics_FindUnitTransferSlot(void *);
extern void MI_CpuCopy8(void *, void *, u32);
extern void MenuGraphics_QueueUnitResourceTransfers(MenuGraphicsUnitTransferSlot *);
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
s32 MenuGraphics_PollUnitResourcePreload(void)
{
    u32 collectedUnits[6];
    s32 resourceEntryIndex;
    s32 collectedUnitCount;
    s32 allResourceReadsComplete;
    MenuGraphicsUnitResourceEntry *resourceEntry;
    allResourceReadsComplete = 1;
    if (gMenuGraphicsSubDisplayTransitionOffsetX[5] != 6) {
        return 0;
    }
    if (gMenuGraphicsLowerSubDisplayTextObjectId[0x15] != 0) {
        gMenuGraphicsLowerSubDisplayTextObjectId[0x15] = 0;
        MenuGraphics_InitializeState();
        collectedUnitCount = UnitList_CollectUnits(8, 0, collectedUnits, 6);
        resourceEntryIndex = 0;
        goto c1;
    b1:
        resourceEntry = &gMenuGraphicsUnitResourceState->resources.unitResourceEntries[resourceEntryIndex];
        resourceEntry->unitKey = (void *)collectedUnits[resourceEntryIndex];
        resourceEntry->readBuffer = MenuGraphics_BeginUnitResourceRead(resourceEntry->unitKey, &resourceEntry->fileEntry, &resourceEntry->readByteCount, 0);
        resourceEntryIndex++;
    c1:
        if (resourceEntryIndex < collectedUnitCount) goto b1;
    }
    if (gMenuGraphicsUnitResourceState != 0) {
        resourceEntryIndex = 0;
        goto c2;
    b2:
        {
            MenuGraphicsUnitTransferSlot *unitTransferSlotAddress;
            resourceEntry = &gMenuGraphicsUnitResourceState->resources.unitResourceEntries[resourceEntryIndex];
            if (resourceEntry->fileEntry != 0) {
                if (MenuGraphics_PollUnitResourceRead(&resourceEntry->fileEntry, resourceEntry->sourcePalette, 0, resourceEntry->readBuffer) != 0) {
                    unitTransferSlotAddress = MenuGraphics_FindUnitTransferSlot(resourceEntry->unitKey);
                    MI_CpuCopy8(resourceEntry->sourcePalette, resourceEntry->stagedPalette, 0x20);
                    resourceEntry->cachedPaletteEffectMode = 0;
                    MenuGraphics_CopyUnitImageFromReadBuffer(resourceEntry, &resourceEntry->readBuffer, 0, 1);
                    if (unitTransferSlotAddress != 0) {
                        MenuGraphics_QueueUnitResourceTransfers(unitTransferSlotAddress);
                    }
                } else {
                    allResourceReadsComplete = 0;
                }
            }
        }
        resourceEntryIndex++;
    c2:
        if (resourceEntryIndex < 0x18) goto b2;
    }
    if (allResourceReadsComplete != 0) {
        gMenuGraphicsLowerSubDisplayTextObjectId[0x15] = 1;
        gMenuGraphicsSubDisplayTransitionOffsetX[5] = 7;
        gMenuGraphicsSubDisplayTransitionOffsetX[7] = 1;
    }
    return allResourceReadsComplete;
}
