#include "types.h"

extern u8 gCommonCTrapPath[];
extern u8 gCommonCKirariPath[];
extern struct { u32 p0; u32 p4; u32 p8; u32 pc; } gEfxAuxSharedPlaybackHeadAndResource;
extern void *FileEntry_Open(void *);
extern u32 FileEntry_GetSize(void *);
extern void *Mem_AllocByCategory(u32, u32);
extern void FileEntry_ReadBlocking(void *, void *, u32);
extern void FileEntry_Close(void *);
extern u32 EfxAux_ParseResource(void *, u32);
extern void Mem_FreeAny(void *);

void EfxCommon_LoadAuxiliaryResources(void)
{
    void *h, *b;
    u32 sz;
    h = FileEntry_Open(gCommonCTrapPath);
    sz = FileEntry_GetSize(h);
    b = Mem_AllocByCategory(sz, 2);
    FileEntry_ReadBlocking(h, b, sz);
    FileEntry_Close(h);
    gEfxAuxSharedPlaybackHeadAndResource.pc = EfxAux_ParseResource(b, 1);
    Mem_FreeAny(b);
    h = FileEntry_Open(gCommonCKirariPath);
    sz = FileEntry_GetSize(h);
    b = Mem_AllocByCategory(sz, 2);
    FileEntry_ReadBlocking(h, b, sz);
    FileEntry_Close(h);
    gEfxAuxSharedPlaybackHeadAndResource.p4 = EfxAux_ParseResource(b, 0);
    Mem_FreeAny(b);
}
