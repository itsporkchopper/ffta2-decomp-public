#include "types.h"

typedef struct { void *archive; u32 fileId; } FsArchiveFileId;

typedef struct FsOverlayInfo {
    u8 pad0[4];
    u32 ramAddress;
} FsOverlayInfo;

typedef struct FsFileStorage {
    u32 f[18];
} FsFileStorage;

extern void FS_InitFile(FsFileStorage *);
extern FsArchiveFileId FS_GetOverlayFileID(FsOverlayInfo *);
extern BOOL FS_OpenFileFast(FsFileStorage *, FsArchiveFileId);
extern u32 FSi_GetOverlayBinarySize(FsOverlayInfo *);
extern void FS_ClearOverlayImage(FsOverlayInfo *);
extern s32 FS_ReadFile(FsFileStorage *, u32, u32);
extern void FS_CloseFile(FsFileStorage *);

BOOL FS_LoadOverlayFile(FsOverlayInfo *overlayInfo)
{
    FsFileStorage file;
    FsArchiveFileId archiveFileId;
    u32 binarySize;

    FS_InitFile(&file);
    archiveFileId = FS_GetOverlayFileID(overlayInfo);
    if (!FS_OpenFileFast(&file, archiveFileId)) {
        return 0;
    }
    binarySize = FSi_GetOverlayBinarySize(overlayInfo);
    FS_ClearOverlayImage(overlayInfo);
    if (binarySize != FS_ReadFile(&file, overlayInfo->ramAddress, binarySize)) {
        FS_CloseFile(&file);
        return 0;
    }
    FS_CloseFile(&file);
    return 1;
}
