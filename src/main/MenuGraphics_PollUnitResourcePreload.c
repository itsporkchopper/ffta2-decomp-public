#include "types.h"
typedef struct { u8 baseImage[0x280]; u8 sourcePalette[0x20]; u8 stagedAndEffectPalettes[0x40]; u32 unitKey; u32 fileHandle; u32 readByteCount; u32 readBufferAddress; u8 cachedPaletteEffectMode; u8 pad2[3]; } MenuGraphicsUnitResourcePreloadEntryView;
typedef struct { u8 unitTransferSlotStorage[0x90]; MenuGraphicsUnitResourcePreloadEntryView unitResourceEntries[0x18]; } MenuGraphicsUnitResourcePreloadStatePrefix;
extern MenuGraphicsUnitResourcePreloadStatePrefix *gMenuGraphicsUnitResourceState;
extern u32 gMenuGraphicsSubDisplayTransitionOffsetX[];
extern u32 gMenuGraphicsLowerSubDisplayTextObjectId[];
extern void MenuGraphics_InitializeState(void);
extern s32 UnitList_CollectUnits(u32, u32, u32 *, u32);
extern u32 MenuGraphics_BeginUnitResourceRead(u32, u32 *, u32 *, u32);
extern s32 MenuGraphics_PollUnitResourceRead(u32 *, u8 *, u32, u32);
extern u32 MenuGraphics_FindUnitTransferSlot(u32);
extern void MI_CpuCopy8(void *, void *, u32);
extern void MenuGraphics_CopyUnitImageFromReadBuffer(MenuGraphicsUnitResourcePreloadEntryView *, u32 *, u32, u32);
extern void MenuGraphics_QueueUnitResourceTransfers(u32);
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
s32 MenuGraphics_PollUnitResourcePreload(void)
{
    u32 collectedUnits[6];
    s32 resourceEntryIndex;
    s32 collectedUnitCount;
    s32 allResourceReadsComplete;
    MenuGraphicsUnitResourcePreloadEntryView *resourceEntry;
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
        resourceEntry = &gMenuGraphicsUnitResourceState->unitResourceEntries[resourceEntryIndex];
        resourceEntry->unitKey = collectedUnits[resourceEntryIndex];
        resourceEntry->readBufferAddress = MenuGraphics_BeginUnitResourceRead(resourceEntry->unitKey, &resourceEntry->fileHandle, &resourceEntry->readByteCount, 0);
        resourceEntryIndex++;
    c1:
        if (resourceEntryIndex < collectedUnitCount) goto b1;
    }
    if (gMenuGraphicsUnitResourceState != 0) {
        resourceEntryIndex = 0;
        goto c2;
    b2:
        {
            u32 unitTransferSlotAddress;
            resourceEntry = &gMenuGraphicsUnitResourceState->unitResourceEntries[resourceEntryIndex];
            if (resourceEntry->fileHandle != 0) {
                if (MenuGraphics_PollUnitResourceRead(&resourceEntry->fileHandle, resourceEntry->sourcePalette, 0, resourceEntry->readBufferAddress) != 0) {
                    unitTransferSlotAddress = MenuGraphics_FindUnitTransferSlot(resourceEntry->unitKey);
                    MI_CpuCopy8(resourceEntry->sourcePalette, resourceEntry->stagedAndEffectPalettes, 0x20);
                    resourceEntry->cachedPaletteEffectMode = 0;
                    MenuGraphics_CopyUnitImageFromReadBuffer(resourceEntry, &resourceEntry->readBufferAddress, 0, 1);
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
