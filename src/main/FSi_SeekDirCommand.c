#include "fs_default_commands.h"
typedef struct { u8 pad[0x34]; u32 fntOffset; } FsArchiveState;
typedef struct { u32 archive; u16 ownId; u16 index; u32 position; } FsDirPosition;
typedef struct { FsArchiveState *archive; u32 pos; } FsTableCursor;
typedef struct { u32 entriesOffset; u16 firstFileIndex; u16 parentDirId; } FsFntEntry;
typedef struct { u8 pad0[8]; FsArchiveState *archive; u8 pad10[0x14]; FsDirPosition dirPosition; u32 pad2c; FsDirPosition requestedPosition; } FsFileState;
extern s32 FSi_ReadTable(FsTableCursor *, void *, u32);
s32 FSi_SeekDirCommand(FSFile *request) {
    FsFileState *dir = (FsFileState *)request;
    FsFntEntry fntEntry;
    FsTableCursor tableCursor;
    FsArchiveState *archive = dir->archive;
    FsDirPosition *requestedPos = &dir->requestedPosition;
    s32 result;
    tableCursor.archive = archive;
    tableCursor.pos = archive->fntOffset + requestedPos->ownId * 8;
    result = FSi_ReadTable(&tableCursor, &fntEntry, 8);
    if (result == 0) {
        dir->dirPosition = *requestedPos;
        if (requestedPos->index == 0 && requestedPos->position == 0) {
            *(u16 *)((u8 *)dir + 0x26) = fntEntry.firstFileIndex;
            *(u32 *)((u8 *)dir + 0x28) = archive->fntOffset + fntEntry.entriesOffset;
        }
        *(u32 *)((u8 *)dir + 0x2c) = fntEntry.parentDirId & 0xfff;
    }
    return result;
}
