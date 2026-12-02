#include "types.h"

typedef struct FsFileState {
    u8 pad0[8];
    u32 archive;
    u32 flags;
    u8 pad10[0x20];
    u32 requestedTop, requestedBottom, requestedFileId;
} FsFileState;

extern u32 FSi_SendCommand(FsFileState *, u32);

BOOL FS_OpenFileDirect(FsFileState *file, u32 archive, u32 top, u32 bottom, u32 fileId)
{
    file->archive = archive;
    file->requestedFileId = fileId;
    file->requestedTop = top;
    file->requestedBottom = bottom;
    if (FSi_SendCommand(file, 7) == 0) {
        return 0;
    }
    file->flags |= 0x10;
    file->flags &= ~0x20;
    return 1;
}
