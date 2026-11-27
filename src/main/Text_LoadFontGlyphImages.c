#include "types.h"
typedef struct { u8 pad0[2]; u16 f2; u8 pad[4]; u32 f8; u8 pad2[0x10]; u16 *f1c; } G;
extern u8 gFontUseMojiImagePath[];
extern G gTextFontPaletteBlockCount;
extern u32 FileEntry_Open(void *);
extern u32 FileEntry_GetSize(void);
extern u16 *Text_AllocateFontResourceBytes();
extern void FileEntry_ReadBlocking(u32, u16 *, u32);
extern void FileEntry_Close(u32);
void Text_LoadFontGlyphImages(void)
{
    u32 h = FileEntry_Open(gFontUseMojiImagePath);
    gTextFontPaletteBlockCount.f8 = FileEntry_GetSize();
    gTextFontPaletteBlockCount.f1c = Text_AllocateFontResourceBytes();
    FileEntry_ReadBlocking(h, gTextFontPaletteBlockCount.f1c, gTextFontPaletteBlockCount.f8);
    gTextFontPaletteBlockCount.f2 = *gTextFontPaletteBlockCount.f1c;
    FileEntry_Close(h);
}
