#include "menu_graphics_unit_resource.h"
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
#pragma opt_common_subs off
typedef struct { u8 pad[0x14]; s32 subDisplayState; } MenuGraphicsSubDisplayStatePrefixView;
extern MenuGraphicsSubDisplayStatePrefixView gMenuGraphicsSubDisplayTransitionOffsetX;
extern void TransferQueue_Push(s32 transferKind, u32 destination, void *sourceBuffer, u32 byteCount);
void MenuGraphics_ReserveAndQueueUnitResourceTransfers(void *key)
{
    u8 *paletteBlock;
    u8 *imageBlock;
    MenuGraphicsUnitTransferSlot *transferSlot;
    s32 i;
    transferSlot = 0;
    if (key == 0) return;
    i = 0;
    goto c1;
b1:
    {
        MenuGraphicsUnitTransferSlot *candidateSlot = &gMenuGraphicsUnitResourceState->resources.transferSlots[i];
        if (candidateSlot->reserved == 0) {
            candidateSlot->reserved = 1;
            transferSlot = candidateSlot;
            candidateSlot->unitKey = key;
            goto d1;
        }
    }
    i++;
c1:
    if (i < MENU_GRAPHICS_UNIT_TRANSFER_SLOT_COUNT) goto b1;
d1:
    {
    i = 0;
    goto c2;
b2:
    {
        MenuGraphicsUnitResourceEntry *resourceEntry = &gMenuGraphicsUnitResourceState->resources.unitResourceEntries[i];
        if (resourceEntry->unitKey == key) {
            imageBlock = resourceEntry->imageData;
            paletteBlock = resourceEntry->stagedPalette;
            goto d2;
        }
    }
    i++;
c2:
    if (i < MENU_GRAPHICS_UNIT_RESOURCE_ENTRY_COUNT) goto b2;
    }
d2:
    if (gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState == 10 || transferSlot == 0) return;
    TransferQueue_Push(0x23, transferSlot->imageTransferByteOffset, imageBlock, 0x280);
    TransferQueue_Push(0x1e, transferSlot->paletteTransferByteOffset, paletteBlock, 0x20);
}
