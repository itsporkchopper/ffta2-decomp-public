#include "types.h"

typedef struct FsArchiveView {
    u8 pad0[0x1c];
    u32 flags;
    u8 pad20[8];
    u32 baseAddress, fatOffset, fatByteCount, fntOffset, fntByteCount, initialFatOffset, initialFntOffset, f44, readCallback, writeCallback, tableReadCallback;
} FsArchiveView;

extern void FSi_ReadMemCallback(void);
extern void FSi_WriteMemCallback(void);

BOOL FS_LoadArchive(FsArchiveView *archive, u32 baseAddress, u32 fatOffset, u32 fatByteCount, u32 fntOffset, u32 fntByteCount, void *readCallback, void *writeCallback)
{
    archive->baseAddress = baseAddress;
    archive->fatByteCount = fatByteCount;
    archive->fatOffset = archive->initialFatOffset = fatOffset;
    archive->fntByteCount = fntByteCount;
    archive->fntOffset = archive->initialFntOffset = fntOffset;
    archive->readCallback = readCallback ? (u32)readCallback : (u32)FSi_ReadMemCallback;
    archive->writeCallback = writeCallback ? (u32)writeCallback : (u32)FSi_WriteMemCallback;
    archive->tableReadCallback = archive->readCallback;
    archive->f44 = 0;
    archive->flags |= 2;
    return 1;
}
