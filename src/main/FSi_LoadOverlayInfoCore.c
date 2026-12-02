#include "types.h"
#pragma opt_propagation off

typedef struct { void *a; u32 b; } FsArchiveFileId;
typedef struct { u8 b[0x20]; } FsOverlayTableEntry;

typedef struct FsOverlayInfo {
    u8 pad0[0x20];
    u32 isArm7, fileTop, fileSize;
} FsOverlayInfo;

typedef struct FsFileState {
    u8 pad0[0x24];
    u32 fileTop, fileBottom;
    u8 pad2c[0x1c];
} FsFileState;

extern void FS_InitFile(FsFileState *);
extern BOOL FS_OpenFileDirect(FsFileState *, u32, u32, u32, u32);
extern s32 FS_ReadFile(FsFileState *, FsOverlayInfo *, u32);
extern void FS_CloseFile(FsFileState *);
extern FsArchiveFileId FS_GetOverlayFileID(FsOverlayInfo *);
extern BOOL FS_OpenFileFast(FsFileState *, FsArchiveFileId);

BOOL FSi_LoadOverlayInfoCore(FsOverlayInfo *overlayInfo, u32 isArm7, u32 overlayId, u32 archive, u32 arm9TableAddress, u32 arm9TableSize, u32 arm7TableAddress, u32 arm7TableSize)
{
    FsFileState file;
    FsArchiveFileId archiveFileId;
    u32 entryOffset;
    FsOverlayTableEntry *tableBase;
    u32 tableSize;

    if (isArm7 == 0) {
        tableSize = arm9TableSize;
        tableBase = (FsOverlayTableEntry *)arm9TableAddress;
    } else {
        tableSize = arm7TableSize;
        tableBase = (FsOverlayTableEntry *)arm7TableAddress;
    }
    entryOffset = overlayId << 5;
    if (entryOffset >= tableSize) {
        return 0;
    }
    FS_InitFile(&file);
    if (!FS_OpenFileDirect(&file, archive, (u32)tableBase + entryOffset, (u32)tableBase + tableSize, -1)) {
        return 0;
    }
    if (FS_ReadFile(&file, overlayInfo, 0x20) != 0x20) {
        FS_CloseFile(&file);
        return 0;
    }
    FS_CloseFile(&file);
    overlayInfo->isArm7 = isArm7;
    archiveFileId = FS_GetOverlayFileID(overlayInfo);
    if (!FS_OpenFileFast(&file, archiveFileId)) {
        return 0;
    }
    overlayInfo->fileTop = file.fileTop;
    overlayInfo->fileSize = file.fileBottom - file.fileTop;
    FS_CloseFile(&file);
    return 1;
}
