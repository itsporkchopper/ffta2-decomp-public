#include "types.h"
extern u8 gUnitCgRomIndexPath[];
extern u8 gUnitSstRomIndexPath[];
extern struct { u32 a, b, c; } gSpriteResourceArchiveIndexLookupBase;
extern u32 FileEntry_Open(void *p);
extern s32 FileEntry_GetSize(u32 h);
extern u32 Mem_AllocFromHeap(s32 a, s32 b, s32 c, s32 d);
extern void FileEntry_ReadBlocking(u32 h, u32 p, s32 n);
extern void FileEntry_Close(u32 h);
void SpriteResource_LoadArchiveIndexes(void)
{
    u32 h;
    s32 n;
    u32 p;
    h = FileEntry_Open(gUnitCgRomIndexPath);
    n = FileEntry_GetSize(h);
    p = Mem_AllocFromHeap(0, n >= 0 ? n : -n, 4, 0);
    gSpriteResourceArchiveIndexLookupBase.b = p;
    FileEntry_ReadBlocking(h, p, n);
    FileEntry_Close(h);
    h = FileEntry_Open(gUnitSstRomIndexPath);
    n = FileEntry_GetSize(h);
    p = Mem_AllocFromHeap(0, n >= 0 ? n : -n, 4, 0);
    gSpriteResourceArchiveIndexLookupBase.c = p;
    FileEntry_ReadBlocking(h, p, n);
    FileEntry_Close(h);
}
