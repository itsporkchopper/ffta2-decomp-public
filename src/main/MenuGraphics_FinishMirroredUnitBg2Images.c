#include "menu_graphics_unit_preview.h"
#include "menu_graphics_unit_resource_io.h"
#include "unit.h"

#pragma opt_lifetimes off

extern void Graphics_Flip4bppTileHorizontally(u8 *);
extern void MI_CpuCopy8(void *, void *, s32);
extern s32 TransferQueue_Push(u32, u32, void *, u32);
extern s32 GraphicsTransferQueue_ContainsTransfer(u32, u32);
#pragma opt_strength_reduction off
s32 MenuGraphics_FinishMirroredUnitBg2Images(u8 *imageScratch, u8 *paletteScratch) {
    s32 i;
    s32 k;
    u8 *paletteEntry;
    s32 allFinished;
    u8 mirroredImage[0x280];
    u8 *imageBlock;
    MenuGraphicsUnitPreviewState *previewState;
    s32 j;
    allFinished = 1;
    i = 0;
    goto cond;
body:
    previewState = &gMenuGraphicsFirstUnitPreviewState[i];
    imageBlock = imageScratch + i * 0x280;
    paletteEntry = paletteScratch + i * 0x20;
    if (previewState->unit == 0) goto next;
    if ((previewState->unit->flags & 0x100) == 0) goto next;
    if (previewState->state == 3) {
        if (MenuGraphics_PollUnitResourceRead(&previewState->fileEntry, paletteEntry, 0, previewState->readBuffer) != 0) {
            MenuGraphics_CopyUnitImageFromReadBuffer(imageBlock, &previewState->readBuffer, 3, 1);
            k = 0;
            goto c1;
        b1:
            Graphics_Flip4bppTileHorizontally(imageBlock + k * 0x20);
            k++;
        c1:
            if (k < 0x14) goto b1;
            k = 0;
            goto c2;
        b2:
            j = k * 4;
            MI_CpuCopy8(imageBlock + (j + 3) * 0x20, mirroredImage + k * 0x80, 0x20);
            MI_CpuCopy8(imageBlock + (j + 2) * 0x20, mirroredImage + (j + 1) * 0x20, 0x20);
            MI_CpuCopy8(imageBlock + (j + 1) * 0x20, mirroredImage + (j + 2) * 0x20, 0x20);
            MI_CpuCopy8(imageBlock + k * 0x80, mirroredImage + (j + 3) * 0x20, 0x20);
            k++;
        c2:
            if (k < 5) goto b2;
            MI_CpuCopy8(mirroredImage, imageBlock, 0x280);
            TransferQueue_Push(0x16, previewState->imageTransferByteOffset, imageBlock, 0x280);
            TransferQueue_Push(0x1f, (i + 2) << 5, paletteEntry, 0x20);
            previewState->state = 4;
        }
        allFinished = 0;
    } else if (previewState->state == 4) {
        if (GraphicsTransferQueue_ContainsTransfer((u32)imageBlock, previewState->imageTransferByteOffset) == 0 && GraphicsTransferQueue_ContainsTransfer((u32)paletteEntry, (i + 2) << 5) == 0) {
            previewState->state = 6;
            goto next;
        }
        allFinished = 0;
    }
next:
    i++;
cond:
    if (i < MENU_GRAPHICS_UNIT_PREVIEW_COUNT) goto body;
    return allFinished;
}
