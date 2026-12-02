#include "fs_rom_archive.h"

#pragma opt_propagation off

typedef struct { FsArchive *archive; u32 fileId; } FsArchiveFileId;

typedef struct FsOverlayInfo {
    u8 pad0[0x20];
    u32 isArm7, fileTop, fileSize;
} FsOverlayInfo;

typedef struct FsFileState {
    u8 pad0[0x24];
    u32 fileTop, fileBottom;
    u8 pad2c[0x1c];
} FsFileState;

extern void MI_CpuCopy8(u8 *, FsOverlayInfo *, u32);
extern void FS_InitFile(FsFileState *);
extern void FS_CloseFile(FsFileState *);
extern FsArchiveFileId FS_GetOverlayFileID(FsOverlayInfo *);
extern BOOL FS_OpenFileFast(FsFileState *, FsArchiveFileId);
extern BOOL FSi_LoadOverlayInfoCore(FsOverlayInfo *, u32, u32, u32, u32, u32, u32, u32);

BOOL FS_LoadOverlayInfo(FsOverlayInfo *overlayInfo, u32 isArm7, u32 overlayId)
{
    FsFileState file;
    FsArchiveFileId archiveFileId;
    FsOverlayTableRegion *tableRegion;
    u8 *tableBase;
    u32 entryOffset;

    if (isArm7 == 0) {
        tableRegion = &gFsArm9OverlayTableRegion;
    } else {
        tableRegion = &gFsArm7OverlayTableRegion;
    }
    tableBase = tableRegion->tableAddress;
    if (tableBase != 0) {
        entryOffset = overlayId << 5;
        if (entryOffset >= tableRegion->tableSize) {
            return 0;
        }
        MI_CpuCopy8(tableBase + entryOffset, overlayInfo, 0x20);
        overlayInfo->isArm7 = isArm7;
        FS_InitFile(&file);
        archiveFileId = FS_GetOverlayFileID(overlayInfo);
        if (!FS_OpenFileFast(&file, archiveFileId)) {
            return 0;
        }
        overlayInfo->fileTop = file.fileTop;
        overlayInfo->fileSize = file.fileBottom - file.fileTop;
        FS_CloseFile(&file);
        return 1;
    } else {
        u32 *p = (u32 *)0x027ffe50;
        return FSi_LoadOverlayInfoCore(overlayInfo, isArm7, overlayId, (u32)&gFsRomArchive, p[0], p[1], p[2], p[3]);
    }
}
