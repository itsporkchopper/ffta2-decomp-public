#include "types.h"
typedef struct { u8 pad0[2]; u16 f2; u8 pad[4]; u32 f8; u8 pad2[0x10]; u16 *f1c; } G;
extern u8 gFontUseMojiImagePath[];
extern G data_0212e4b0;
extern u32 FileEntry_Open(void *);
extern u32 FileEntry_GetSize(void);
extern u16 *Text_AllocateFontResourceBytes();
extern void FileEntry_ReadBlocking(u32, u16 *, u32);
extern void FileEntry_Close(u32);
void Text_LoadFontGlyphImages(void)
{
    u32 h = FileEntry_Open(gFontUseMojiImagePath);
    data_0212e4b0.f8 = FileEntry_GetSize();
    data_0212e4b0.f1c = Text_AllocateFontResourceBytes();
    FileEntry_ReadBlocking(h, data_0212e4b0.f1c, data_0212e4b0.f8);
    data_0212e4b0.f2 = *data_0212e4b0.f1c;
    FileEntry_Close(h);
}
