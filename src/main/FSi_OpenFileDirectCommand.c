#include "fs_default_commands.h"
typedef struct { u8 pad[0x20]; u32 fileId; u32 fileTop; u32 fileBottom; u32 filePosition; u32 requestedTop; u32 requestedBottom; u32 requestedFileId; } FsFileState;
s32 FSi_OpenFileDirectCommand(FSFile *request) {
    FsFileState *file = (FsFileState *)request;
    file->fileTop = file->requestedTop;
    file->filePosition = file->requestedTop;
    file->fileBottom = file->requestedBottom;
    file->fileId = file->requestedFileId;
    return 0;
}
