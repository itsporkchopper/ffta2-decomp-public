#include "types.h"

typedef struct EfxBg3ResourceUploadView { u8 pad[0x18]; u16 screenFormatCode; u16 pad2; u32 screenDataByteCount, sourcePaletteAddress, modulatedPaletteAddress, palettedScreenDataAddress, screenDataAddress; } EfxBg3ResourceUploadView;
extern void TransferQueue_Push(s32 transferKind, s32 destinationByteOffset, u32 sourceAddress, u32 byteCount);

s32 EfxElement_QueueBg3ResourceUploads(EfxBg3ResourceUploadView *bg3Resource)
{
    if (bg3Resource == 0) return 0;
    if (bg3Resource->screenFormatCode == 8) {
        if (bg3Resource->sourcePaletteAddress != 0) {
            TransferQueue_Push(0xf, 0, bg3Resource->sourcePaletteAddress, 0x200);
        }
        if (bg3Resource->palettedScreenDataAddress != 0) {
            TransferQueue_Push(0xd, 0, bg3Resource->palettedScreenDataAddress, bg3Resource->screenDataByteCount);
        }
    } else if (bg3Resource->screenFormatCode == 0x18) {
        if (bg3Resource->screenDataAddress != 0) {
            TransferQueue_Push(0xd, 0, bg3Resource->screenDataAddress, bg3Resource->screenDataByteCount);
        }
    }
    return 1;
}
