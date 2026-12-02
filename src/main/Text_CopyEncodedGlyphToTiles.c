#include "types.h"
extern void MI_CpuFill8(void *, u32, u32);
extern void Text_CopyEncodedGlyph(u8, u8 *, u32, u8 *);
extern void Graphics_ConvertIndexedImageToTiles(u8 *dst, u8 *src, s32 destinationFormat, s32 sourceFormat, u8 widthPixels, u8 heightPixels, u32 pal);
void Text_CopyEncodedGlyphToTiles(u32 encodedGlyph, u8 *dst, u8 *tab, u32 pal)
{
    u8 buf[0x40];
    if (tab == 0) {
        MI_CpuFill8(dst, 0, 0x80);
        return;
    }
    Text_CopyEncodedGlyph((u32)(u8)encodedGlyph, buf, 0x40, tab);
    Graphics_ConvertIndexedImageToTiles(dst, buf, 0, 2, 0x10, 0x10, pal);
}
