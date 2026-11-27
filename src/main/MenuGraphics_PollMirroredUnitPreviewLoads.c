#include "types.h"
typedef struct { s32 state; u32 unitAddress; u32 spriteYFx12; u32 spriteYStepFx12; u32 fileHandle; u32 readByteCount; u32 readBufferAddress; u32 imageTransferByteOffset; u32 overlayYFx12; u8 pad[4]; } MenuGraphicsUnitPreviewStateView;
typedef struct { u32 f0; u32 unitAddress; u32 imageDestinationAddress; u32 paletteDestinationAddress; } MenuGraphicsUnitResourceTransferView;
extern MenuGraphicsUnitPreviewStateView gMenuGraphicsFirstUnitPreviewState[];
extern struct { u8 pad[0x1c]; u32 f1c; } gMenuGraphicsSharedSubObjResource5LoadPrefix;
extern struct { u8 pad[0x18]; u32 f18; } gMenuGraphicsUnitStripObjPaletteResource;
extern u32 MenuGraphics_BeginUnitResourceRead(u32, u32 *, u32 *, s32);
extern s32 MenuGraphics_PollUnitResourceRead(u32 *, u32, s32, u32);
extern void MenuGraphics_CopyUnitImageFromReadBuffer(u8 *, u32 *, s32, s32);
extern void Graphics_Flip4bppTileHorizontally(u8 *);
extern void MI_CpuCopy8(void *, void *, s32);
extern s32 TransferQueue_Push(u32, u32, void *, u32);
extern s32 GraphicsTransferQueue_ContainsTransfer(u32, u32);
extern void MenuGraphics_QueueUnitResourceTransfers(MenuGraphicsUnitResourceTransferView *);
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
s32 MenuGraphics_PollMirroredUnitPreviewLoads(u8 *imageScratchBuffer, u32 paletteScratchAddress) {
    u8 mirroredImageScratch[0x280];
    MenuGraphicsUnitResourceTransferView nextPreviewTransfer;
    s32 r;
    s32 previewIndex;
    s32 k;
    MenuGraphicsUnitPreviewStateView *previewState;
    s32 j;
    r = 1;
    previewIndex = 0;
    goto cond;
body:
    {
        previewState = &gMenuGraphicsFirstUnitPreviewState[previewIndex];
        if (previewState->state == 2) {
            r = 0;
            goto next;
        }
        if (previewState->state == 3) {
            if (previewState->fileHandle == 0) {
                previewState->readBufferAddress = MenuGraphics_BeginUnitResourceRead(previewState->unitAddress, &previewState->fileHandle, &previewState->readByteCount, 0);
            } else if (MenuGraphics_PollUnitResourceRead(&previewState->fileHandle, paletteScratchAddress, 0, previewState->readBufferAddress) != 0) {
                MenuGraphics_CopyUnitImageFromReadBuffer(imageScratchBuffer, &previewState->readBufferAddress, 3, 1);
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
            r = 0;
            goto next;
        }
        if (previewState->state == 4) {
            if (GraphicsTransferQueue_ContainsTransfer((u32)imageScratchBuffer, previewState->imageTransferByteOffset) != 0) goto next;
            if (GraphicsTransferQueue_ContainsTransfer(paletteScratchAddress, (previewIndex + 2) << 5) != 0) goto next;
            previewState->state = 5;
            if (previewIndex >= 5) goto next;
            if (gMenuGraphicsFirstUnitPreviewState[(u32)(previewIndex + 1)].state != 1) goto next;
            gMenuGraphicsFirstUnitPreviewState[(u32)(previewIndex + 1)].state = 2;
            nextPreviewTransfer.unitAddress = ((MenuGraphicsUnitPreviewStateView *)((u8 *)gMenuGraphicsFirstUnitPreviewState + 4))[(u32)(previewIndex + 1)].state;
            nextPreviewTransfer.imageDestinationAddress = gMenuGraphicsSharedSubObjResource5LoadPrefix.f1c + 0x1680;
            nextPreviewTransfer.paletteDestinationAddress = gMenuGraphicsUnitStripObjPaletteResource.f18 + 0xa0;
            MenuGraphics_QueueUnitResourceTransfers(&nextPreviewTransfer);
        }
    }
next:
    previewIndex++;
cond:
    if (previewIndex < 6) goto body;
    return r;
}
