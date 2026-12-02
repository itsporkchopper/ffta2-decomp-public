#include "fs_rom_archive.h"

typedef struct { FsArchive *archive; u32 fileId; } FsArchiveFileId;
typedef struct { u8 pad[0x18]; u32 fileId; } FsOverlayInfo;


FsArchiveFileId FS_GetOverlayFileID(FsOverlayInfo *overlayInfo)
{
    FsArchiveFileId archiveFileId;
    archiveFileId.archive = &gFsRomArchive;
    archiveFileId.fileId = overlayInfo->fileId;
    return archiveFileId;
}
