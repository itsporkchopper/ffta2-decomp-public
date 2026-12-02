#ifndef FS_ROM_ARCHIVE_H
#define FS_ROM_ARCHIVE_H

#include "types.h"

typedef struct FsArchive FsArchive;
typedef struct FsFile FsFile;

typedef struct {
    void *head;
    void *tail;
} FsArchiveThreadQueue;

typedef u32 (*FsArchiveRead)(FsArchive *, void *, u32, u32);
typedef u32 (*FsArchiveWrite)(FsArchive *, const void *, u32, u32);
typedef u32 (*FsArchiveProcedure)(FsFile *, u32);

struct FsArchive {
    union {
        char characters[4];
        u32 packed;
    } name;
    FsArchive *next;
    FsArchive *previous;
    FsArchiveThreadQueue syncQueue;
    FsArchiveThreadQueue statusQueue;
    u32 flags;
    FsFile *fileListPrevious;
    FsFile *fileListNext;
    u32 baseOffset;
    u32 fatOffset;
    u32 fatLength;
    u32 fntOffset;
    u32 fntLength;
    u32 storedFatOffset;
    u32 storedFntOffset;
    void *tableMemory;
    FsArchiveRead read;
    FsArchiveWrite write;
    FsArchiveRead readTable;
    FsArchiveProcedure procedure;
    u32 procedureFlags;
};

typedef struct {
    u8 *tableAddress;
    u32 tableSize;
} FsOverlayTableRegion;

extern FsOverlayTableRegion gFsArm9OverlayTableRegion;
extern FsOverlayTableRegion gFsArm7OverlayTableRegion;
extern FsArchive gFsRomArchive;

void FS_InitArchive(FsArchive *archive);

#endif
