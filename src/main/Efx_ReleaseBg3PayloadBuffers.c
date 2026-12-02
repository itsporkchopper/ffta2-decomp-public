#include "types.h"

typedef struct EfxBg3ResourceView { u8 pad[0x10]; u32 widthPixels, heightPixels; u16 screenFormatCode; u16 pad2; u32 screenDataByteCount, sourcePaletteAddress, modulatedPaletteAddress, palettedScreenDataAddress, screenDataAddress; } EfxBg3ResourceView;
extern void Mem_FreeAny(u32 ptr);

void Efx_ReleaseBg3PayloadBuffers(EfxBg3ResourceView *bg3Resource)
{
    if (bg3Resource->sourcePaletteAddress != 0) {
        Mem_FreeAny(bg3Resource->sourcePaletteAddress);
        bg3Resource->sourcePaletteAddress = 0;
    }
    if (bg3Resource->modulatedPaletteAddress != 0) {
        Mem_FreeAny(bg3Resource->modulatedPaletteAddress);
        bg3Resource->modulatedPaletteAddress = 0;
    }
    if (bg3Resource->palettedScreenDataAddress != 0) {
        Mem_FreeAny(bg3Resource->palettedScreenDataAddress);
        bg3Resource->palettedScreenDataAddress = 0;
    }
    if (bg3Resource->screenDataAddress != 0) {
        Mem_FreeAny(bg3Resource->screenDataAddress);
        bg3Resource->screenDataAddress = 0;
    }
    bg3Resource->widthPixels = 0;
    bg3Resource->heightPixels = 0;
    bg3Resource->screenFormatCode = 0;
    bg3Resource->screenDataByteCount = 0;
}
