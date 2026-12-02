#include "menu_graphics_unit_resource.h"
typedef struct { u8 pad[0x14]; s32 subDisplayState; } MenuGraphicsSubDisplayStatePrefixView;
extern MenuGraphicsSubDisplayStatePrefixView gMenuGraphicsSubDisplayTransitionOffsetX;
extern u32 MenuGraphics_FindUnitResourceBufferIndex(void *unit);
extern void TransferQueue_Push(s32 transferKind, u32 destination, void *sourceBuffer, u32 byteCount);

void MenuGraphics_QueueUnitResourceTransfers(MenuGraphicsUnitTransferSlot *transferSlot)
{
    u32 entryByteOffset = MenuGraphics_FindUnitResourceBufferIndex(transferSlot->unitKey) * sizeof(MenuGraphicsUnitResourceEntry);
    u8 *menuGraphicsUnitResourceState = (u8 *)gMenuGraphicsUnitResourceState;
    u8 *stagedPaletteBase = menuGraphicsUnitResourceState + (
        sizeof(MenuGraphicsUnitTransferSlot[MENU_GRAPHICS_UNIT_TRANSFER_SLOT_COUNT]) +
        MENU_GRAPHICS_UNIT_RESOURCE_IMAGE_BYTES + MENU_GRAPHICS_UNIT_RESOURCE_PALETTE_BYTES);
    u8 *baseImageBase = menuGraphicsUnitResourceState + sizeof(MenuGraphicsUnitTransferSlot[MENU_GRAPHICS_UNIT_TRANSFER_SLOT_COUNT]);
    if (gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState == 10) return;
    TransferQueue_Push(0x23, transferSlot->imageTransferByteOffset, baseImageBase + entryByteOffset, MENU_GRAPHICS_UNIT_RESOURCE_IMAGE_BYTES);
    TransferQueue_Push(0x1e, transferSlot->paletteTransferByteOffset, stagedPaletteBase + entryByteOffset, MENU_GRAPHICS_UNIT_RESOURCE_PALETTE_BYTES);
}
