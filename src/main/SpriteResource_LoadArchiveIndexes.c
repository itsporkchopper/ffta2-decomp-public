#include "types.h"
extern u8 gUnitCgRomIndexPath[];
extern u8 gUnitSstRomIndexPath[];
extern struct { u32 a, b, c; } gSpriteResourceArchiveIndexLookupBase;
extern u32 FileEntry_Open(void *pathAddress);
extern s32 FileEntry_GetSize(u32 entry);
extern u32 Mem_AllocFromHeap(s32 heapId, s32 size, s32 unusedParameter, s32 fromFront);
extern void FileEntry_ReadBlocking(u32 entry, u32 destinationAddress, s32 n);
extern void FileEntry_Close(u32 slot);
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
