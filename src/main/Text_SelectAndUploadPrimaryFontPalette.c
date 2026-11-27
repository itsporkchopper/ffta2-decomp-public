#include "types.h"
extern struct { u8 pad[0x14]; u8 *f14; u8 *f18; } gTextFontPaletteBlockCount;
extern void MI_CpuCopy8(void *, void *, u32);
extern void Text_UploadFontPalettes(void);
void Text_SelectAndUploadPrimaryFontPalette(s32 m)
{
    if (m == 0) {
        MI_CpuCopy8(gTextFontPaletteBlockCount.f18 + 0x80, gTextFontPaletteBlockCount.f14, 8);
    } else if (m == 1) {
        MI_CpuCopy8(gTextFontPaletteBlockCount.f18, gTextFontPaletteBlockCount.f14, 8);
    } else if (m == 2) {
        MI_CpuCopy8(gTextFontPaletteBlockCount.f18 + 0x88, gTextFontPaletteBlockCount.f14, 8);
    } else {
        return;
    }
    Text_UploadFontPalettes();
}
