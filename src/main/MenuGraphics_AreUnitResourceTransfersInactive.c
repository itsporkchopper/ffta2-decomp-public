#include "menu_graphics_unit_resource.h"
extern u32 MenuGraphics_FindUnitResourceBufferIndex(void *unit);
extern s32 GraphicsTransferQueue_ContainsTransfer(void *sourceBuffer, u32 destination);

s32 MenuGraphics_AreUnitResourceTransfersInactive(MenuGraphicsUnitTransferSlot *transferSlot)
{
    u32 entryByteOffset = MenuGraphics_FindUnitResourceBufferIndex(transferSlot->unitKey) * sizeof(MenuGraphicsUnitResourceEntry);
    u8 *menuGraphicsUnitResourceState = (u8 *)gMenuGraphicsUnitResourceState;
    u8 *stagedPaletteBase;
    stagedPaletteBase = menuGraphicsUnitResourceState + (
        sizeof(MenuGraphicsUnitTransferSlot[MENU_GRAPHICS_UNIT_TRANSFER_SLOT_COUNT]) +
        MENU_GRAPHICS_UNIT_RESOURCE_IMAGE_BYTES + MENU_GRAPHICS_UNIT_RESOURCE_PALETTE_BYTES);
    if (GraphicsTransferQueue_ContainsTransfer(menuGraphicsUnitResourceState + sizeof(MenuGraphicsUnitTransferSlot[MENU_GRAPHICS_UNIT_TRANSFER_SLOT_COUNT]) + entryByteOffset, transferSlot->imageTransferByteOffset) == 0) {
        if (GraphicsTransferQueue_ContainsTransfer(stagedPaletteBase + entryByteOffset, transferSlot->paletteTransferByteOffset) == 0) return 1;
    }
    return 0;
}
