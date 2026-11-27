#include "types.h"

typedef struct EfxBg3PayloadReadView { u8 pad[0x10]; u32 widthPixels, heightPixels; u16 screenFormatCode; u16 pad2; u32 screenDataByteCount, sourcePaletteAddress, modulatedPaletteAddress, palettedScreenDataAddress, screenDataAddress; } EfxBg3PayloadReadView;
extern void Efx_ReleaseBg3PayloadBuffers(EfxBg3PayloadReadView *bg3Resource);
extern void MI_CpuCopy8(void *source, void *destination, u32 byteCount);
extern void *Mem_AllocByCategory(u32 allocationSize, s32 allocationCategory);
extern void *Mem_AllocTailByCategory(u32 allocationSize, s32 allocationCategory);

u8 *Efx_ReadBg3ResourcePayload(EfxBg3PayloadReadView *bg3Resource, u8 *payloadCursor)
{
    Efx_ReleaseBg3PayloadBuffers(bg3Resource);
    MI_CpuCopy8(payloadCursor, &bg3Resource->widthPixels, 4);
    MI_CpuCopy8(payloadCursor + 4, &bg3Resource->heightPixels, 4);
    MI_CpuCopy8(payloadCursor + 8, &bg3Resource->screenFormatCode, 2);
    MI_CpuCopy8(payloadCursor + 10, &bg3Resource->screenDataByteCount, 4);
    payloadCursor += 14;
    if (bg3Resource->screenFormatCode == 8) {
        bg3Resource->sourcePaletteAddress = (u32)Mem_AllocByCategory(0x200, 0);
        bg3Resource->modulatedPaletteAddress = (u32)Mem_AllocByCategory(0x200, 0);
        MI_CpuCopy8(payloadCursor, (void *)bg3Resource->sourcePaletteAddress, 0x200);
        payloadCursor += 0x200;
        bg3Resource->palettedScreenDataAddress = (u32)Mem_AllocTailByCategory(bg3Resource->screenDataByteCount, 2);
        MI_CpuCopy8(payloadCursor, (void *)bg3Resource->palettedScreenDataAddress, bg3Resource->screenDataByteCount);
        payloadCursor += bg3Resource->screenDataByteCount;
    } else {
        bg3Resource->screenDataAddress = (u32)Mem_AllocTailByCategory(bg3Resource->screenDataByteCount, 2);
        MI_CpuCopy8(payloadCursor, (void *)bg3Resource->screenDataAddress, bg3Resource->screenDataByteCount);
        payloadCursor += bg3Resource->screenDataByteCount;
    }
    return payloadCursor;
}
