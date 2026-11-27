#include "types.h"
extern struct { u8 pad[0x28]; u32 f28; } gTextFontPaletteBlockCount;
extern u8 gMsgRomIndexPathFmt[];
extern void Mem_FreeThunk();
extern u32 Language_GetResourceIndex(void);
extern void OS_SPrintf();
extern u32 FileEntry_Open();
extern u32 FileEntry_GetSize(void);
extern u32 Mem_AllocFromHeap();
extern void FileEntry_ReadBlocking();
extern void FileEntry_Close();
void Msg_LoadLocalizedArchiveIndex(void)
{
    u8 buf[0x40];
    u32 h, sz, r;
    if (gTextFontPaletteBlockCount.f28 != 0) {
        Mem_FreeThunk();
        gTextFontPaletteBlockCount.f28 = 0;
    }
    OS_SPrintf(buf, gMsgRomIndexPathFmt, Language_GetResourceIndex());
    h = FileEntry_Open(buf);
    sz = FileEntry_GetSize();
    r = Mem_AllocFromHeap(0, sz, 6, 0);
    gTextFontPaletteBlockCount.f28 = r;
    FileEntry_ReadBlocking(h, r, sz);
    FileEntry_Close(h);
}
