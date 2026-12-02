#include "types.h"

typedef struct { u32 archive, fileId; } FsArchiveFileId;

extern BOOL FS_ConvertPathToFileID(FsArchiveFileId *, u32 path);
extern BOOL FS_OpenFileFast(u32, FsArchiveFileId);

BOOL FS_OpenFile(u32 file, u32 pathAddress)
{
    FsArchiveFileId archiveFileId;
    if (FS_ConvertPathToFileID(&archiveFileId, pathAddress)) {
        if (FS_OpenFileFast(file, archiveFileId)) {
            return 1;
        }
    }
    return 0;
}
