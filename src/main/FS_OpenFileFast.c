#include "types.h"

typedef struct { u32 archive, fileId; } FsArchiveFileId;

typedef struct FsFileState {
    u8 pad0[8];
    u32 archive;
    u32 flags;
    u8 pad10[0x20];
    FsArchiveFileId requestedFile;
} FsFileState;

extern u32 FSi_SendCommand(FsFileState *, u32);

BOOL FS_OpenFileFast(FsFileState *file, FsArchiveFileId archiveFileId)
{
    if (archiveFileId.archive == 0) {
        return 0;
    }
    file->archive = archiveFileId.archive;
    file->requestedFile = archiveFileId;
    if (FSi_SendCommand(file, 6) == 0) {
        return 0;
    }
    file->flags |= 0x10;
    file->flags &= ~0x20;
    return 1;
}
