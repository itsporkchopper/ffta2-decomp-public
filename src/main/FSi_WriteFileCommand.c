#include "fs_default_commands.h"
typedef struct FsArchiveState FsArchiveState;
typedef struct { u8 pad0[8]; FsArchiveState *archive; u32 flags; u8 pad10[0x1c]; u32 filePosition; const void *writeSrc; u32 requestedLength; u32 writeLength; } FsFileState;
struct FsArchiveState { u8 pad[0x48]; s32 (*readFunc)(FsArchiveState *, void *, u32, u32); s32 (*writeFunc)(FsArchiveState *, const void *, u32, u32); };
s32 FSi_WriteFileCommand(FSFile *request) {
    FsFileState *file = (FsFileState *)request;
    FsArchiveState *archive = file->archive;
    const void *source = file->writeSrc;
    u32 pos = file->filePosition;
    u32 writeLength = file->writeLength;
    file->filePosition = pos + writeLength;
    return archive->writeFunc(archive, source, pos, writeLength);
}
