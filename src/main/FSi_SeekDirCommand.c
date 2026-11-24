#include "types.h"
typedef struct { u8 pad[0x34]; u32 fntOffset; } P;
typedef struct { u32 archive; u16 ownId; u16 index; u32 position; } T;
typedef struct { P *archive; u32 pos; } X;
typedef struct { u32 start; u16 index; u16 parent; } B;
typedef struct { u8 pad0[8]; P *archive; u8 pad10[0x14]; T dirPosition; u32 pad2c; T requestedPosition; } F;
extern s32 FSi_ReadTable(X *, void *, u32);
s32 FSi_SeekDirCommand(F *dir) {
    B fntEntry;
    X tableCursor;
    P *archive = dir->archive;
    T *requestedPos = &dir->requestedPosition;
    s32 result;
    tableCursor.archive = archive;
    tableCursor.pos = archive->fntOffset + requestedPos->ownId * 8;
    result = FSi_ReadTable(&tableCursor, &fntEntry, 8);
    if (result == 0) {
        dir->dirPosition = *requestedPos;
        if (requestedPos->index == 0 && requestedPos->position == 0) {
            *(u16 *)((u8 *)dir + 0x26) = fntEntry.index;
            *(u32 *)((u8 *)dir + 0x28) = archive->fntOffset + fntEntry.start;
        }
        *(u32 *)((u8 *)dir + 0x2c) = fntEntry.parent & 0xfff;
    }
    return result;
}
