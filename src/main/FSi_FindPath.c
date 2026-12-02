#include "types.h"

typedef struct {
    u32 archive;
    u16 ownId;
    u16 index;
    u32 position;
} FsDirPosition;

typedef struct FsArchiveState {
    u8 pad0[0x1c];
    u32 flags;
} FsArchiveState;

typedef struct FsFileState {
    u8 pad0[8];
    u32 archive;
    u8 padc[0x24];
    FsDirPosition requestedPosition;
    u8 *path;
    u32 isDirectory;
    u32 out;
} FsFileState;

extern FsDirPosition gFsCurrentDirectory;
extern FsArchiveState *FS_FindArchive(u8 *, u32);
extern u32 FSi_SendCommand(FsFileState *, u32);

static inline BOOL chk(FsArchiveState *p)
{
    switch (p->flags & 2) {
    default:
        return 1;
    case 0:
        return 0;
    }
}

u32 FSi_FindPath(FsFileState *file, u8 *path, u32 fileOut, u32 directoryOut)
{
    FsDirPosition startPosition;
    s32 i;
    FsArchiveState *archive;

    if (path[0] == '/' || path[0] == '\\') {
        startPosition.ownId = 0;
        startPosition.archive = gFsCurrentDirectory.archive;
        startPosition.position = 0;
        startPosition.index = 0;
        path++;
    } else {
        startPosition = gFsCurrentDirectory;
        i = 0;
        do {
            u32 pathChar = path[i];
            if (pathChar == 0 || pathChar == '/' || pathChar == '\\') {
                break;
            }
            if (pathChar == ':') {
                archive = FS_FindArchive(path, i);
                if (archive == 0) {
                    return 0;
                }
                if (!chk(archive)) {
                    return 0;
                }
                startPosition.archive = (u32)archive;
                startPosition.position = 0;
                startPosition.index = 0;
                startPosition.ownId = 0;
                path += i + 1;
                if (*path == '/' || *path == '\\') {
                    path++;
                }
                break;
            }
            i++;
        } while (i <= 3);
    }
    file->archive = startPosition.archive;
    file->path = path;
    file->requestedPosition = startPosition;
    if (directoryOut != 0) {
        file->isDirectory = 1;
        file->out = directoryOut;
    } else {
        file->isDirectory = 0;
        file->out = fileOut;
    }
    return FSi_SendCommand(file, 4);
}
