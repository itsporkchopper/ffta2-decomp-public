#include "types.h"
extern struct { u8 pad[0x14]; u8 *activePaletteBlocks; u8 *paletteSourceTable; } gTextFontPaletteBlockCount;
extern void MI_CpuCopy8(void *, void *, u32);
extern void Text_UploadFontPalettes(void);
void Text_SelectAndUploadPrimaryFontPalette(s32 paletteMode)
{
    if (paletteMode == 0) {
        MI_CpuCopy8(gTextFontPaletteBlockCount.paletteSourceTable + 0x80, gTextFontPaletteBlockCount.activePaletteBlocks, 8);
    } else if (paletteMode == 1) {
        MI_CpuCopy8(gTextFontPaletteBlockCount.paletteSourceTable, gTextFontPaletteBlockCount.activePaletteBlocks, 8);
    } else if (paletteMode == 2) {
        MI_CpuCopy8(gTextFontPaletteBlockCount.paletteSourceTable + 0x88, gTextFontPaletteBlockCount.activePaletteBlocks, 8);
    } else {
        return;
    }
    Text_UploadFontPalettes();
}
