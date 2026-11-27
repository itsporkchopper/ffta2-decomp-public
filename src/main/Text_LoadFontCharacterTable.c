#include "types.h"
typedef struct { u8 pad[0xc]; u32 fc; u32 f10; } G;
extern u8 gFontUseMojiTablePath[];
extern G gTextFontPaletteBlockCount;
extern u32 FileEntry_Open(void *);
extern u32 FileEntry_GetSize(void);
extern u32 Text_AllocateFontResourceBytes();
extern void FileEntry_ReadBlocking(u32, u32, u32);
extern void FileEntry_Close(u32);
void Text_LoadFontCharacterTable(void)
{
    u32 h = FileEntry_Open(gFontUseMojiTablePath);
    gTextFontPaletteBlockCount.f10 = FileEntry_GetSize();
    gTextFontPaletteBlockCount.fc = Text_AllocateFontResourceBytes();
    FileEntry_ReadBlocking(h, gTextFontPaletteBlockCount.fc, gTextFontPaletteBlockCount.f10);
    FileEntry_Close(h);
}
