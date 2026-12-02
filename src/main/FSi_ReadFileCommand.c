#include "fs_default_commands.h"
typedef struct FsArchiveState FsArchiveState;
typedef struct { u8 pad0[8]; FsArchiveState *archive; u32 flags; u8 pad10[0x1c]; u32 filePosition; void *readDst; u32 requestedLength; u32 readLength; } FsFileState;
struct FsArchiveState { u8 pad[0x48]; s32 (*readFunc)(FsArchiveState *, void *, u32, u32); s32 (*writeFunc)(FsArchiveState *, const void *, u32, u32); };
s32 FSi_ReadFileCommand(FSFile *request) {
    FsFileState *file = (FsFileState *)request;
    FsArchiveState *archive = file->archive;
    void *destination = file->readDst;
    u32 pos = file->filePosition;
    u32 readLength = file->readLength;
    file->filePosition = pos + readLength;
    return archive->readFunc(archive, destination, pos, readLength);
}
