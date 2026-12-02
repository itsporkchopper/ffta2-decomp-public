#include "menu_graphics_unit_preview.h"
#include "menu_graphics_unit_resource_io.h"
#include "menu_graphics_unit_transfer_slot.h"
#include "menu_graphics_shared_sub_resources.h"
#include "unit.h"

extern void Graphics_Flip4bppTileHorizontally(u8 *);
extern void MI_CpuCopy8(void *, void *, s32);
extern s32 TransferQueue_Push(u32, u32, void *, u32);
extern s32 GraphicsTransferQueue_ContainsTransfer(u32, u32);
extern void MenuGraphics_QueueUnitResourceTransfers(MenuGraphicsUnitTransferSlot *);
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
s32 MenuGraphics_PollMirroredUnitPreviewLoads(u8 *imageScratchBuffer, u32 paletteScratchAddress) {
    u8 mirroredImageScratch[0x280];
    MenuGraphicsUnitTransferSlot nextPreviewTransfer;
    s32 allLoadsComplete;
    s32 previewIndex;
    s32 k;
    MenuGraphicsUnitPreviewState *previewState;
    s32 j;
    allLoadsComplete = 1;
    previewIndex = 0;
    goto cond;
body:
    {
        previewState = &gMenuGraphicsFirstUnitPreviewState[previewIndex];
        if (previewState->state == 2) {
            allLoadsComplete = 0;
            goto next;
        }
        if (previewState->state == 3) {
            if (previewState->fileEntry == 0) {
                previewState->readBuffer = MenuGraphics_BeginUnitResourceRead(previewState->unit, &previewState->fileEntry, &previewState->readByteCount, 0);
            } else if (MenuGraphics_PollUnitResourceRead(&previewState->fileEntry, (void *)paletteScratchAddress, 0, previewState->readBuffer) != 0) {
                MenuGraphics_CopyUnitImageFromReadBuffer(imageScratchBuffer, &previewState->readBuffer, 3, 1);
                k = 0;
                goto c1;
            b1:
                Graphics_Flip4bppTileHorizontally(imageScratchBuffer + k * 0x20);
                k++;
            c1:
                if (k < 0x14) goto b1;
                k = 0;
                goto c2;
            b2:
                {
                    j = k * 4;
                    MI_CpuCopy8(imageScratchBuffer + (j + 3) * 0x20, mirroredImageScratch + k * 0x80, 0x20);
                    MI_CpuCopy8(imageScratchBuffer + (j + 2) * 0x20, mirroredImageScratch + (j + 1) * 0x20, 0x20);
                    MI_CpuCopy8(imageScratchBuffer + (j + 1) * 0x20, mirroredImageScratch + (j + 2) * 0x20, 0x20);
                    MI_CpuCopy8(imageScratchBuffer + k * 0x80, mirroredImageScratch + (j + 3) * 0x20, 0x20);
                }
                k++;
            c2:
                if (k < 5) goto b2;
                MI_CpuCopy8(mirroredImageScratch, imageScratchBuffer, 0x280);
                TransferQueue_Push(0x16, previewState->imageTransferByteOffset, imageScratchBuffer, 0x280);
                TransferQueue_Push(0x1f, (previewIndex + 2) << 5, (void *)paletteScratchAddress, 0x20);
                previewState->state = 4;
            }
            allLoadsComplete = 0;
            goto next;
        }
        if (previewState->state == 4) {
            if (GraphicsTransferQueue_ContainsTransfer((u32)imageScratchBuffer, previewState->imageTransferByteOffset) != 0) goto next;
            if (GraphicsTransferQueue_ContainsTransfer(paletteScratchAddress, (previewIndex + 2) << 5) != 0) goto next;
            previewState->state = 5;
            if (previewIndex >= MENU_GRAPHICS_UNIT_PREVIEW_COUNT - 1) goto next;
            if (gMenuGraphicsFirstUnitPreviewState[(u32)(previewIndex + 1)].state != 1) goto next;
            gMenuGraphicsFirstUnitPreviewState[(u32)(previewIndex + 1)].state = 2;
            /* Base the load at the first preview's unit field to preserve its relocation. */
            nextPreviewTransfer.unitKey = *(Unit **)((u8 *)gMenuGraphicsFirstUnitPreviewState
                + sizeof(((MenuGraphicsUnitPreviewState *)0)->state)
                + (u32)(previewIndex + 1) * sizeof(MenuGraphicsUnitPreviewState));
            nextPreviewTransfer.imageTransferByteOffset = gMenuGraphicsSharedSubObjResource5LoadPrefix.textureOffset + 0x1680;
            nextPreviewTransfer.paletteTransferByteOffset = gMenuGraphicsUnitStripObjPaletteResource.paletteOffset + 0xa0;
            MenuGraphics_QueueUnitResourceTransfers(&nextPreviewTransfer);
        }
    }
next:
    previewIndex++;
cond:
    if (previewIndex < MENU_GRAPHICS_UNIT_PREVIEW_COUNT) goto body;
    return allLoadsComplete;
}
