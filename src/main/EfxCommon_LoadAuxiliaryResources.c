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
    void *fileEntry, *fileBuffer;
    u32 fileSize;
    fileEntry = FileEntry_Open(gCommonCTrapPath);
    fileSize = FileEntry_GetSize(fileEntry);
    fileBuffer = Mem_AllocByCategory(fileSize, 2);
    FileEntry_ReadBlocking(fileEntry, fileBuffer, fileSize);
    FileEntry_Close(fileEntry);
    gEfxAuxSharedPlaybackHeadAndResource.pc = EfxAux_ParseResource(fileBuffer, 1);
    Mem_FreeAny(fileBuffer);
    fileEntry = FileEntry_Open(gCommonCKirariPath);
    fileSize = FileEntry_GetSize(fileEntry);
    fileBuffer = Mem_AllocByCategory(fileSize, 2);
    FileEntry_ReadBlocking(fileEntry, fileBuffer, fileSize);
    FileEntry_Close(fileEntry);
    gEfxAuxSharedPlaybackHeadAndResource.p4 = EfxAux_ParseResource(fileBuffer, 0);
    Mem_FreeAny(fileBuffer);
}
