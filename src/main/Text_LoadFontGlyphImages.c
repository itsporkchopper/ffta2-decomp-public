#include "types.h"
typedef struct { u8 pad0[2]; u16 encodedGlyphLimit; u8 pad[4]; u32 glyphImageByteCount; u8 pad2[0x10]; u16 *glyphImageData; } TextFontResourcesView;
extern u8 gFontUseMojiImagePath[];
extern TextFontResourcesView gTextFontPaletteBlockCount;
extern u32 FileEntry_Open(void *);
extern u32 FileEntry_GetSize(u32 entry);
extern u16 *Text_AllocateFontResourceBytes(u32 byteCount);
extern void FileEntry_ReadBlocking(u32, u16 *, u32);
extern void FileEntry_Close(u32);
void Text_LoadFontGlyphImages(void)
{
    u32 fileEntry = FileEntry_Open(gFontUseMojiImagePath);
    gTextFontPaletteBlockCount.glyphImageData = Text_AllocateFontResourceBytes(gTextFontPaletteBlockCount.glyphImageByteCount = FileEntry_GetSize(fileEntry));
    FileEntry_ReadBlocking(fileEntry, gTextFontPaletteBlockCount.glyphImageData, gTextFontPaletteBlockCount.glyphImageByteCount);
    gTextFontPaletteBlockCount.encodedGlyphLimit = *gTextFontPaletteBlockCount.glyphImageData;
    FileEntry_Close(fileEntry);
}
