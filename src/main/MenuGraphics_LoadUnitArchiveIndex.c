#include "types.h"
extern struct { u32 pad[2]; u32 f8; } gMenuGraphicsSubDisplayTransitionOffsetX;
extern u8 gAtlRomIndexPath[];
extern u32 FileEntry_Open(void *);
extern u32 FileEntry_GetSize(u32);
extern u32 Mem_AllocFromHeap(s32, u32, s32, s32);
extern void FileEntry_ReadBlocking(u32, u32, u32);
extern void FileEntry_Close(u32);
void MenuGraphics_LoadUnitArchiveIndex(void)
{
    u32 h, n;
    h = FileEntry_Open(gAtlRomIndexPath);
    n = FileEntry_GetSize(h);
    gMenuGraphicsSubDisplayTransitionOffsetX.f8 = Mem_AllocFromHeap(0, n, 6, 0);
    FileEntry_ReadBlocking(h, gMenuGraphicsSubDisplayTransitionOffsetX.f8, n);
    FileEntry_Close(h);
}
