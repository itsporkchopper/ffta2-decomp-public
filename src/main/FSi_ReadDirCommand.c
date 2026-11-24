#include "types.h"
typedef struct P P;
typedef struct { u32 archive; u16 h4; u16 h6; u32 dirPosition; u32 isDirectory; u32 nameLength; u8 name[1]; } D;
typedef struct { P *archive; u32 pos; } X;
typedef struct { u8 pad0[8]; P *archive; u8 pad[0x1a]; u16 fileIndex; u32 dirPosition; u32 parentDirId; D *entry; u32 skipName; } F;
typedef struct { u8 nameFlags; u8 pad; u16 directoryId; } Bf;
extern s32 FSi_ReadTable(X *, void *, u32);
s32 FSi_ReadDirCommand(F *dir) {
    D *entry = dir->entry;
    X tableCursor;
    Bf entryHeader;
    s32 result;
    s32 nameFlags;
    tableCursor.archive = dir->archive;
    tableCursor.pos = dir->dirPosition;
    result = FSi_ReadTable(&tableCursor, &entryHeader, 1);
    if (result != 0) return result;
    nameFlags = entryHeader.nameFlags;
    entry->nameLength = nameFlags & 0x7f;
    entry->isDirectory = (nameFlags >> 7) & 1;
    if (entry->nameLength == 0) return 1;
    if (dir->skipName == 0) {
        result = FSi_ReadTable(&tableCursor, entry->name, entry->nameLength);
        if (result != 0) return result;
        entry->name[entry->nameLength] = 0;
    } else {
        tableCursor.pos += entry->nameLength;
    }
    if (entry->isDirectory != 0) {
        result = FSi_ReadTable(&tableCursor, &entryHeader.directoryId, 2);
        if (result != 0) return result;
        entry->archive = (u32)dir->archive;
        entry->h4 = entryHeader.directoryId & 0xfff;
        entry->h6 = 0;
        entry->dirPosition = 0;
    } else {
        entry->archive = (u32)dir->archive;
        *(u32 *)&entry->h4 = dir->fileIndex;
        dir->fileIndex++;
    }
    dir->dirPosition = tableCursor.pos;
    return result;
}
